#include "huffman.h"
#include "header.h"
#include "IQZZ_iDCT.h"

Bloc ***decoupage_mcu(BitReader *bitReader, JPGImage *const image)
{
    Bloc ***MCU = malloc(3 * sizeof(Bloc **));
    // verifier si malloc a reussi
    if (!MCU)
    {
        printf("Erreur - malloc mcu\n");
        return NULL;
    }
    // initialiser les blocs de l'image
    MCU[0] = NULL; // Y
    MCU[1] = NULL; // Cb
    MCU[2] = NULL; // Cr
    uint8_t h = image->components_table[0]->facteur_horizontal;
    uint8_t v = image->components_table[0]->facteur_vertical;

    for (uint16_t i = 0; i < image->nombre_de_composants; i++)
    {
        MCU[i] = malloc(h * v * sizeof(Bloc *));
        // verifier si malloc a reussi
        if (!MCU[i])
        {
            printf("Erreur - malloc mcu\n");
            for (uint8_t j = 0; j < i; j++)
            {
                free(MCU[j]);
            }
            free(MCU);
            return NULL;
        }
        // initialiser les blocs de l'image
        for (uint16_t j = 0; j < h * v; j++)
        {
            MCU[i][j] = NULL;
        }
        uint8_t h_i = image->components_table[i]->facteur_horizontal;
        uint8_t v_i = image->components_table[i]->facteur_vertical;
        // printf("h = %d, v = %d\n", h_i, v_i);
        for (uint16_t j = 0; j < h_i * v_i; j++)
        {
            uint16_t *block = malloc(64 * sizeof(uint16_t));
            // verifier si malloc a reussi
            if (!block)
            {
                printf("Erreur - malloc block\n");
                for (uint8_t k = 0; k < i; k++)
                {
                    for (uint8_t l = 0; l < h_i * v_i; l++)
                    {
                        free_bloc(MCU[k][l]);
                    }
                    free(MCU[k]);
                }
                for (uint8_t k = 0; k < j; k++)
                {
                    free_bloc(MCU[i][k]);
                }
                free(MCU[i]);
                free(MCU);
                return NULL;
            }
            uint8_t indice_AC = image->components_table[i]->huffmanAC_table_id;
            uint8_t indice_DC = image->components_table[i]->huffmanDC_table_id;
            uint16_t *previousDC = &image->components_table[i]->previousDC;
            // printf("%d, %d, %d\n", indice_AC, indice_DC, previousDC);

            // printf("\n[ DC/AC] ");
            Decode_huffman(bitReader, image->tablesHuffAC[indice_AC], image->tablesHuffDC[indice_DC], block, previousDC);

            // printf("\n[  bloc] ");
            // for (int i = 0; i < 64; i++) {
            //         printf("%x ", block[i]);
            // }

            inverse_quantization(block, image->tablesDQT[image->components_table[i]->tq_id]);
            // printf("\n[iquant] ");
            // for (int i = 0; i < 64; i++) {
            //     printf("%x ", block[i]);
            // }

            Bloc_16 *bloc_zig_zague = zig_zag(block);

            if (bloc_zig_zague == NULL)
            {
                printf("Erreur - malloc bloc zig zag\n");
                free(block);
                for (uint8_t k = 0; k < i; k++)
                {
                    for (uint8_t l = 0; l < h_i * v_i; l++)
                    {
                        free_bloc(MCU[k][l]);
                    }
                    free(MCU[k]);
                }
                for (uint8_t k = 0; k < j; k++)
                {
                    free_bloc(MCU[i][k]);
                }
                free(MCU[i]);
                free(MCU);
                return NULL;
            }

            // printf("\n[   izz] ");
            // for (int i = 0; i < 8; i++) {
            //     for (int j = 0; j < 8; j++) {
            //         printf("%x ", bloc_zig_zage->matrice[i][j]);
            //     }
            // }
            free(block); // free block <3
            Bloc *blocfinal = fast_IDCT(bloc_zig_zague);

            // verifier si malloc a reussi
            if (!blocfinal)
            {
                printf("Erreur - malloc bloc final iDCT\n");
                free_bloc_16(bloc_zig_zague);
                for (uint8_t k = 0; k < i; k++)
                {
                    for (uint8_t l = 0; l < h_i * v_i; l++)
                    {
                        free_bloc(MCU[k][l]);
                    }
                    free(MCU[k]);
                }
                for (uint8_t k = 0; k < j; k++)
                {
                    free_bloc(MCU[i][k]);
                }
                free(MCU[i]);
                free(MCU);
                return NULL;
            }

            free_bloc_16(bloc_zig_zague);

            // printf("\n[  idct] ");
            // for (uint8_t i = 0; i < 8; i++) {
            //     for (uint8_t j = 0; j < 8; j++) {
            //         printf("%x ", blocfinal->matrice[i][j]);
            //     }
            // }
            // printf("\n");

            MCU[i][j] = blocfinal;
        }
    }
    return MCU;
}

void free_mcu(Bloc ***MCU, JPGImage *const image, bool free_blocs)
{
    uint8_t h = image->components_table[0]->facteur_horizontal;
    uint8_t v = image->components_table[0]->facteur_vertical;

    for (uint8_t k = 0; k < image->nombre_de_composants; k++)
    {
        if (free_blocs)
        {
            for (uint8_t j = 0; j < h * v; j++)
            {
                if (MCU[k][j] != NULL)
                {
                    free_bloc(MCU[k][j]);
                }
            }
        }
        free(MCU[k]);
    }
    free(MCU);
}