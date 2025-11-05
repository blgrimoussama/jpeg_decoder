#include "write_ppm.h"

char *replaceFileExtensiontoPPMorPGM(char *filename, bool Black_and_White)
{
    int i = 0;

    while (filename[i] != '\0')
    {
        if (filename[i] == '.')
        {
            break;
        }
        i++;
    }

    filename[i + 1] = 'p';
    filename[i + 2] = Black_and_White ? 'g' : 'p';
    filename[i + 3] = 'm';
    filename[i + 4] = '\0';

    return filename;
}

int write_ppm_to_file(JPGImage *const image)
{
    Bloc ***red = image->ColorRBlocs;
    Bloc ***green = image->ColorGBlocs;
    Bloc ***blue = image->ColorBBlocs;
    Bloc ***luminance = image->ColorYBlocs;

    uint16_t height = image->hauteur;
    uint16_t width = image->largeur;

    bool Noir_et_blanc = image->nombre_de_composants == 1 ? 1 : 0;

    // printf("%d", width);
    char *ppm_filename = replaceFileExtensiontoPPMorPGM(image->filename, Noir_et_blanc);
    FILE *output_file = fopen(ppm_filename, "wb");

    if (!output_file)
    {
        perror("Erreur lors de l'ouverture du fichier");
        return EXIT_FAILURE;
    }
    int p_version = Noir_et_blanc ? 5 : 6;
    // il y a aussi P6
    fprintf(output_file, "P%d\n", p_version);

    fprintf(output_file, "%d %d\n255\n", width, height);

    if (Noir_et_blanc)
    {
        for (uint16_t i = 0; i < height; i++)
        {
            for (uint16_t j = 0; j < width; j++)
            {
                // trouver les indices du bloc auquel apartient ce pixel (i, j)
                uint16_t bloc_i = i / 8;
                uint16_t bloc_j = j / 8;
                Bloc *bloc_Y = luminance[bloc_i][bloc_j];

                uint8_t k = i % 8;
                uint8_t l = j % 8;

                fwrite(&bloc_Y->matrice[k][l], 1, 1, output_file);
            }
        }
    }
    else
    {
        for (uint16_t i = 0; i < height; i++)
        {
            for (uint16_t j = 0; j < width; j++)
            {
                // trouver les indices du bloc auquel apartient ce pixel (i, j)
                uint16_t bloc_i = i / 8;
                uint16_t bloc_j = j / 8;
                Bloc *bloc_R = red[bloc_i][bloc_j];
                Bloc *bloc_G = green[bloc_i][bloc_j];
                Bloc *bloc_B = blue[bloc_i][bloc_j];

                uint8_t k = i % 8;
                uint8_t l = j % 8;

                // printf("i = %d, j = %d, bloc = (%d, %d) k = %d, l = %d\n", i, j, bloc_i, bloc_j, k, l);
                // fprintf(output_file, "%d %d %d ",
                // bloc_R.matrice[k][l], bloc_G.matrice[k][l], bloc_B.matrice[k][l]);
                // faut traiter le cas NB pgm et Couleur ppm
                fwrite(&bloc_R->matrice[k][l], 1, 1, output_file);
                fwrite(&bloc_G->matrice[k][l], 1, 1, output_file);
                fwrite(&bloc_B->matrice[k][l], 1, 1, output_file);
            }
        }
    }

    fclose(output_file);
    return EXIT_SUCCESS;
}