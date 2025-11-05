#include "YCbCr_to_RGB.h"

int YCbCrToRGB(JPGImage *const image)
{
    Bloc  ***luminance        = image->ColorYBlocs;
    Bloc  ***blue_chrominance = image->ColorCbBlocs;
    Bloc  ***red_chrominance  = image->ColorCrBlocs;

    // printf("size of luminance : %d", sizeof(luminance)/sizeof(luminance[0]));
    uint16_t rows    = (image->hauteur+7)/8;
    uint16_t columns = (image->largeur+7)/8;

    // for (int i = 0; i < rows; i++) {
    //     for (int j = 0; j < columns; j++) {
    //         printf("%d, %d, %X\n", i, j, image->ColorYBlocs[i][j]->matrice[0][0]);
    //     }
    // }
    
    Bloc ***R;
    R = malloc(rows * sizeof(Bloc**));
    Bloc ***G;
    G = malloc(rows * sizeof(Bloc**));
    Bloc ***B;
    B = malloc(rows * sizeof(Bloc**));

    // for (int i = 0; i < 30; i++) {
    //     R[i] = malloc(3 * sizeof(Bloc*));
    //     G[i] = malloc(3 * sizeof(Bloc*));
    //     B[i] = malloc(3 * sizeof(Bloc*));
    //     for (int j = 0; j < 30; j++) {
    //         R[i][j] = malloc(30 * sizeof(Bloc));
    //         G[i][j] = malloc(30 * sizeof(Bloc));
    //         B[i][j] = malloc(30 * sizeof(Bloc));
    //         R[i][j]->matrice = &matrix;
    //         // G[i][j]->matrice = &matrix;
    //         // B[i][j]->matrice = &matrix;
    //     }
    // }
    float sup = 255.0;
    float zero = 0.0;

    for (int i = 0; i < rows; i++) {
            R[i] = malloc(columns * sizeof(Bloc*));
            G[i] = malloc(columns * sizeof(Bloc*));
            B[i] = malloc(columns * sizeof(Bloc*));
            for (int j = 0; j < columns; j++) {
                R[i][j] = malloc(sizeof(Bloc));
                G[i][j] = malloc(sizeof(Bloc));
                B[i][j] = malloc(sizeof(Bloc));

                R[i][j]->matrice = malloc(sizeof(unsigned char[8][8]));
                G[i][j]->matrice = malloc(sizeof(unsigned char[8][8]));
                B[i][j]->matrice = malloc(sizeof(unsigned char[8][8]));
            
                // printf("i = %d, j = %d", i, j);
                for (int k = 0; k < 8; k++) {
                    for (int l = 0; l < 8; l++) {
                        double y = (double) luminance[i][j]->matrice[k][l];
                        double cb = (double) blue_chrominance[i][j]->matrice[k][l];
                        double cr = (double) red_chrominance[i][j]->matrice[k][l];
                        double r = y - .0009267 * (cb - 128.0) + 1.4016868 * (cr - 128.0);
                        double g = y - .3436954  * (cb - 128.0) - .7141690 * (cr - 128.0);
                        double b = y + 1.7721604  * (cb - 128.0) + .0009902 * (cr - 128.0);
                        if (r < zero) r = zero;
                        if (r > sup) r = sup;
                        if (g < zero) g = zero;
                        if (g > sup) g = sup;
                        if (b < zero) b = zero;
                        if (b > sup) b = sup;
                    
                    R[i][j]->matrice[k][l] = (unsigned char) r;
                    G[i][j]->matrice[k][l] = (unsigned char) g;
                    B[i][j]->matrice[k][l] = (unsigned char) b;
                }
            }
        }
    }
    image->ColorRBlocs = R;
    image->ColorGBlocs = G;
    image->ColorBBlocs = B;
    return EXIT_SUCCESS;
}