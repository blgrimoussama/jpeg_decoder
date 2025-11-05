#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

#include "header.h"
#include "YCbCr_to_RGB.h"
#include "write_ppm.h"
#include "IQZZ_iDCT.h"
#include "MCU.h"
#include "Upsampling.h"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        /*
            Si y'a pas au moins un argument en ligne de commandes, on
            boude.
        */
        fprintf(stderr, "Usage: %s fichier.jpeg\n", argv[0]);
        return EXIT_FAILURE;
    };

    JPGImage image;
    image.filename = argv[1];
    image.correct = true;

    // initialisation des tables
    for (uint8_t i = 0; i < 4; i++)
    {
        image.tablesDQT[i] = NULL;
        image.tablesHuffDC[i] = NULL;
        image.tablesHuffAC[i] = NULL;
    }
    // initialisation des tables de composants
    for (uint8_t i = 0; i < 3; i++)
    {
        image.components_table[i] = NULL;
    }
    image.nombre_de_composants = 0;
    image.ColorYBlocs = NULL;
    image.ColorCbBlocs = NULL;
    image.ColorCrBlocs = NULL;
    image.ColorRBlocs = NULL;
    image.ColorGBlocs = NULL;
    image.ColorBBlocs = NULL;

    BitReader *bit_reader = createBitReader(&image);
    readHeader(bit_reader, &image);
    if (image.correct == false)
    {
        free_image(&image);
        destroyBitReader(bit_reader);
        exit(EXIT_FAILURE);
    }
    // printDQT(&image);
    // printSOF0(&image);
    // printDHT(&image);
    // printSOS(&image);

    uint16_t rows = (image.hauteur + 7) / 8;
    uint16_t columns = (image.largeur + 7) / 8;

    uint16_t mcu_largeur = (image.components_table[0]->facteur_horizontal);
    uint16_t mcu_hauteur = (image.components_table[0]->facteur_vertical);

    uint16_t nbr_mcu_rows = (rows + mcu_hauteur - 1) / mcu_hauteur;
    uint16_t nbr_mcu_columns = (columns + mcu_largeur - 1) / mcu_largeur;

    uint16_t rows_hyp = nbr_mcu_rows * mcu_hauteur;
    uint16_t columns_hyp = nbr_mcu_columns * mcu_largeur;

    Bloc ****YCbCr;
    YCbCr = malloc(3 * sizeof(Bloc ***));
    // verifier si malloc a reussi
    if (!YCbCr)
    {
        fprintf(stderr, "Erreur - malloc YCbCr\n");
        free_image(&image);
        destroyBitReader(bit_reader);
        return EXIT_FAILURE;
    }
    // initialiser les blocs de l'image
    for (uint8_t m = 0; m < image.nombre_de_composants; m++)
    {
        YCbCr[m] = malloc(rows_hyp * sizeof(Bloc **));
        // verifier si malloc a reussi
        if (!YCbCr[m])
        {
            fprintf(stderr, "Erreur - malloc YCbCr\n");
            for (uint8_t i = 0; i < m; i++)
            {
                free(YCbCr[i]);
            }
            free(YCbCr);
            free_image(&image);
            destroyBitReader(bit_reader);
            return EXIT_FAILURE;
        }
    }

    Bloc ***MCU;
    for (uint16_t i = 0; i < nbr_mcu_rows; i++)
    {
        // On alloue de la memoire pour les lignes de YCbCr
        for (uint8_t k = 0; k < mcu_hauteur; k++)
        {
            for (uint8_t m = 0; m < image.nombre_de_composants; m++)
            {
                YCbCr[m][i * mcu_hauteur + k] = malloc(columns_hyp * sizeof(Bloc *));
                // verifier si malloc a reussi
                if (!YCbCr[m][i * mcu_hauteur + k])
                {
                    fprintf(stderr, "Erreur - malloc YCbCr\n");
                    for (uint8_t j = 0; j < image.nombre_de_composants; j++)
                    {
                        for (uint8_t q = 0; q < i; q++)
                        {
                            for (uint8_t p = 0; p < mcu_hauteur; p++)
                            {
                                // liberer les blocs de l'image
                                for (uint8_t l = 0; l < columns_hyp; l++)
                                {
                                    free_bloc(YCbCr[j][q * mcu_hauteur + p][l]);
                                }
                                free(YCbCr[j][q * mcu_hauteur + p]);
                            }
                        }
                        for (uint8_t l = 0; l < k; l++)
                        {
                            free(YCbCr[j][i * mcu_hauteur + l]);
                        }
                        free(YCbCr[j]);
                    }
                    free(YCbCr);
                    free_image(&image);
                    destroyBitReader(bit_reader);
                    return EXIT_FAILURE;
                }
            }
        }
        for (uint16_t j = 0; j < nbr_mcu_columns; j++)
        {
            // printf("\n*** mcu %d", nbr_mcu_columns * i + j);

            MCU = decoupage_mcu(bit_reader, &image);
            // verifier la construction de la MCU
            if (MCU == NULL)
            {
                fprintf(stderr, "Erreur lors de la construction de la MCU\n");
                free_image(&image);
                for (uint8_t m = 0; m < image.nombre_de_composants; m++)
                {
                    for (uint8_t q = 0; q < i; q++)
                    {
                        for (uint8_t k = 0; k < mcu_hauteur; k++)
                        {
                            // liberer les blocs de l'image
                            for (uint8_t l = 0; l < columns_hyp; l++)
                            {
                                free_bloc(YCbCr[m][q * mcu_hauteur + k][l]);
                            }
                            free(YCbCr[m][q * mcu_hauteur + k]);
                        }
                    }
                    free(YCbCr[m]);
                }
                free(YCbCr);
                destroyBitReader(bit_reader);
                return EXIT_FAILURE;
            }

            upsampling(MCU, &image);

            // verifier si upsampling a reussi
            if (image.correct == false)
            {
                fprintf(stderr, "Erreur lors de l'upsampling\n");
                free_mcu(MCU, &image, true);
                for (uint8_t m = 0; m < image.nombre_de_composants; m++)
                {
                    for (uint8_t q = 0; q <= i; q++)
                    {
                        for (uint8_t k = 0; k < mcu_hauteur; k++)
                        {
                            // liberer les blocs de l'image
                            for (uint8_t l = 0; l < columns_hyp; l++)
                            {
                                free_bloc(YCbCr[m][q * mcu_hauteur + k][l]);
                            }
                            free(YCbCr[m][q * mcu_hauteur + k]);
                        }
                    }
                    free(YCbCr[m]);
                }
                free(YCbCr);
                free_image(&image);
                destroyBitReader(bit_reader);
                return EXIT_FAILURE;
            }

            // le petit zig zag de chaque MCU
            uint8_t next_bloc_idx = 0;
            for (uint8_t y = 0; y < mcu_hauteur; y++)
            {
                for (uint8_t x = 0; x < mcu_largeur; x++)
                {
                    for (uint8_t k = 0; k < image.nombre_de_composants; k++)
                    {
                        YCbCr[k][i * mcu_hauteur + y][j * mcu_largeur + x] = MCU[k][next_bloc_idx];
                    }
                    next_bloc_idx++;
                }
            }
            // free MCU
            free_mcu(MCU, &image, false);
        }
    }

    // Verifier qu'on est bien à la fin du fichier
    unsigned char high = readByte(bit_reader);
    unsigned char low = readByte(bit_reader);

    if (high != FF || low != EOI)
    {
        printf("Erreur : un marqueur EOI est attendu\n");
        destroyBitReader(bit_reader);
        free(YCbCr);
        free_image(&image);
        return EXIT_FAILURE;
    }

    // On n'a plus besoin du BitReader
    destroyBitReader(bit_reader);
    if (image.nombre_de_composants == 1)
    {
        image.ColorYBlocs = YCbCr[0];
    }
    else
    {
        image.ColorYBlocs = YCbCr[0];
        image.ColorCbBlocs = YCbCr[1];
        image.ColorCrBlocs = YCbCr[2];
        YCbCrToRGB(&image);
    }
    write_ppm_to_file(&image);

    // printSOF0(&image);
    free(YCbCr);
    free_image(&image);

    /* On se congratule. */
    return EXIT_SUCCESS;
}