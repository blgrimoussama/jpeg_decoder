#include "IQZZ_iDCT.h"
#include <math.h>
double C(double Ep)
{
    return Ep == 0.0 ? (1 / sqrt(2)) : 1;
}

Bloc *iDCT(Bloc_16 *bloc)
{
    double (*matrice)[8] = malloc(sizeof(double[8][8]));

    // verifier si malloc a reussi
    if (!matrice)
    {
        // printf("Erreur - malloc matrice iDCT\n");
        return NULL;
    }

    const double pi = 3.141592653589793;
    for (uint8_t i = 0; i < 8; i++)
    {
        for (uint8_t j = 0; j < 8; j++)
        {

            double somme = 0;

            for (uint8_t k = 0; k < 8; k++)
            {
                for (uint8_t m = 0; m < 8; m++)
                {

                    double x = (double)i;
                    double y = (double)j;
                    double lam = (double)k;
                    double mu = (double)m;
                    int16_t int_coefl = (int16_t)(bloc->matrice)[k][m];
                    double coefl = (double)int_coefl;
                    // printf("print dans idct : %d, %d, %X, %lf\n", k, m, bloc->matrice[k][m], coefl);
                    somme += C(lam) * C(mu) * cos(((2 * x + 1) * lam * pi) / 16.0) * cos(((2 * y + 1) * mu * pi) / 16.0) * coefl;
                }
            }
            matrice[i][j] = (double)somme / 4.0;
            // printf("%d, %d, %lf, \n", i, j, matrice[i][j]);
        }
    }

    double sup = 255.0;
    double zero = 0.0;
    unsigned char (*matfinale)[8] = malloc(sizeof(unsigned char[8][8]));

    // verifier si malloc a reussi
    if (!matfinale)
    {
        // printf("Erreur - malloc matrice finale iDCT\n");
        free(matrice);
        return NULL;
    }

    for (uint8_t i = 0; i < 8; i++)
    {
        for (uint8_t j = 0; j < 8; j++)
        {
            matrice[i][j] += 128.0;
            if (matrice[i][j] < zero)
            {
                matrice[i][j] = zero;
            }
            if (matrice[i][j] > sup)
            {
                matrice[i][j] = sup;
            }

            // printf("%d, %d, %X, ", i, j, matfinale[i][j]);

            // printf("%lf, \n", matrice[i][j]);
            matfinale[i][j] = (unsigned char)round(matrice[i][j]);
        }
    }
    free(matrice);
    Bloc *bloc_final = malloc(sizeof(Bloc));

    // verifier si malloc a reussi
    if (!bloc_final)
    {
        // printf("Erreur - malloc bloc final iDCT\n");
        free(matfinale);
        return NULL;
    }

    bloc_final->matrice = matfinale;
    return bloc_final;
}

const double cos_table[9] = {1.0,
                             0.9807852,
                             0.9238795,
                             0.8314696,
                             0.7017067,
                             0.5555702,
                             0.3826834,
                             0.1950903,
                             0.0};

double butterfly_inv_0(double O0, double O1)
{
    return (O0 + O1) / 2.0;
}

double butterfly_inv_1(double O0, double O1)
{
    return (O0 - O1) / 2.0;
}

double rotation_inv_0(double O0, double O1, double k, uint8_t num_coef)
{
    return 1.0 / k * (O0 * cos_table[num_coef] - O1 * cos_table[8 - num_coef]);
}

double rotation_inv_1(double O0, double O1, double k, uint8_t num_coef)
{
    return 1.0 / k * (O1 * cos_table[num_coef] + O0 * cos_table[8 - num_coef]);
}

Bloc *fast_IDCT(Bloc_16 *bloc)
{
    // passage en double
    double (*bloc_float)[8] = malloc(sizeof(double[8][8]));

    // verifier si malloc a reussi
    if (!bloc_float)
    {
        // printf("Erreur - malloc bloc float\n");
        return NULL;
    }

    for (uint8_t i = 0; i < 8; i++)
    {
        for (uint8_t j = 0; j < 8; j++)
        {
            bloc_float[i][j] = (double)(int16_t)(bloc->matrice)[i][j];
        }
    }

    // sur les lignes
    for (uint8_t i = 0; i < 8; i++)
    {

        double array[8];

        // 1st step
        array[0] = bloc_float[i][0];
        array[1] = bloc_float[i][4];
        array[2] = bloc_float[i][2];
        array[3] = bloc_float[i][6];
        array[4] = butterfly_inv_1(bloc_float[i][1], bloc_float[i][7]);
        array[5] = bloc_float[i][3] / sqrt(2);
        array[6] = bloc_float[i][5] / sqrt(2);
        array[7] = butterfly_inv_0(bloc_float[i][1], bloc_float[i][7]);

        // 2nd step
        bloc_float[i][0] = butterfly_inv_0(array[0], array[1]);
        bloc_float[i][1] = butterfly_inv_1(array[0], array[1]);
        bloc_float[i][2] = rotation_inv_0(array[2], array[3], sqrt(2), 6.0);
        bloc_float[i][3] = rotation_inv_1(array[2], array[3], sqrt(2), 6.0);
        bloc_float[i][4] = butterfly_inv_0(array[4], array[6]);
        bloc_float[i][5] = butterfly_inv_1(array[7], array[5]);
        bloc_float[i][6] = butterfly_inv_1(array[4], array[6]);
        bloc_float[i][7] = butterfly_inv_0(array[7], array[5]);

        // 3rd step
        array[0] = butterfly_inv_0(bloc_float[i][0], bloc_float[i][3]);
        array[1] = butterfly_inv_0(bloc_float[i][1], bloc_float[i][2]);
        array[2] = butterfly_inv_1(bloc_float[i][1], bloc_float[i][2]);
        array[3] = butterfly_inv_1(bloc_float[i][0], bloc_float[i][3]);
        array[4] = rotation_inv_0(bloc_float[i][4], bloc_float[i][7], 1.0, 3.0);
        array[5] = rotation_inv_0(bloc_float[i][5], bloc_float[i][6], 1.0, 1.0);
        array[6] = rotation_inv_1(bloc_float[i][5], bloc_float[i][6], 1.0, 1.0);
        array[7] = rotation_inv_1(bloc_float[i][4], bloc_float[i][7], 1.0, 3.0);

        // 4th step
        bloc_float[i][0] = butterfly_inv_0(array[0], array[7]);
        bloc_float[i][1] = butterfly_inv_0(array[1], array[6]);
        bloc_float[i][2] = butterfly_inv_0(array[2], array[5]);
        bloc_float[i][3] = butterfly_inv_0(array[3], array[4]);
        bloc_float[i][4] = butterfly_inv_1(array[3], array[4]);
        bloc_float[i][5] = butterfly_inv_1(array[2], array[5]);
        bloc_float[i][6] = butterfly_inv_1(array[1], array[6]);
        bloc_float[i][7] = butterfly_inv_1(array[0], array[7]);
    }

    // sur les colonnes
    for (uint8_t i = 0; i < 8; i++)
    {

        float array[8];

        // 1st step
        array[0] = bloc_float[0][i];
        array[1] = bloc_float[4][i];
        array[2] = bloc_float[2][i];
        array[3] = bloc_float[6][i];
        array[4] = butterfly_inv_1(bloc_float[1][i], bloc_float[7][i]);
        array[5] = bloc_float[3][i] / sqrt(2);
        array[6] = bloc_float[5][i] / sqrt(2);
        array[7] = butterfly_inv_0(bloc_float[1][i], bloc_float[7][i]);

        // 2nd step
        bloc_float[0][i] = butterfly_inv_0(array[0], array[1]);
        bloc_float[1][i] = butterfly_inv_1(array[0], array[1]);
        bloc_float[2][i] = rotation_inv_0(array[2], array[3], sqrt(2), 6.0);
        bloc_float[3][i] = rotation_inv_1(array[2], array[3], sqrt(2), 6.0);
        bloc_float[4][i] = butterfly_inv_0(array[4], array[6]);
        bloc_float[5][i] = butterfly_inv_1(array[7], array[5]);
        bloc_float[6][i] = butterfly_inv_1(array[4], array[6]);
        bloc_float[7][i] = butterfly_inv_0(array[7], array[5]);

        // 3rd step
        array[0] = butterfly_inv_0(bloc_float[0][i], bloc_float[3][i]);
        array[1] = butterfly_inv_0(bloc_float[1][i], bloc_float[2][i]);
        array[2] = butterfly_inv_1(bloc_float[1][i], bloc_float[2][i]);
        array[3] = butterfly_inv_1(bloc_float[0][i], bloc_float[3][i]);
        array[4] = rotation_inv_0(bloc_float[4][i], bloc_float[7][i], 1.0, 3.0);
        array[5] = rotation_inv_0(bloc_float[5][i], bloc_float[6][i], 1.0, 1.0);
        array[6] = rotation_inv_1(bloc_float[5][i], bloc_float[6][i], 1.0, 1.0);
        array[7] = rotation_inv_1(bloc_float[4][i], bloc_float[7][i], 1.0, 3.0);

        // 4th step
        bloc_float[0][i] = butterfly_inv_0(array[0], array[7]);
        bloc_float[1][i] = butterfly_inv_0(array[1], array[6]);
        bloc_float[2][i] = butterfly_inv_0(array[2], array[5]);
        bloc_float[3][i] = butterfly_inv_0(array[3], array[4]);
        bloc_float[4][i] = butterfly_inv_1(array[3], array[4]);
        bloc_float[5][i] = butterfly_inv_1(array[2], array[5]);
        bloc_float[6][i] = butterfly_inv_1(array[1], array[6]);
        bloc_float[7][i] = butterfly_inv_1(array[0], array[7]);
    }

    // passage en int
    unsigned char (*matfinale)[8] = malloc(sizeof(unsigned char[8][8]));

    // verifier si malloc a reussi
    if (!matfinale)
    {
        // printf("Erreur - malloc matfinale\n");
        free(bloc_float);
        return NULL;
    }

    float sup = 255.0;
    float zero = 0.0;
    for (uint8_t i = 0; i < 8; i++)
    {
        for (uint8_t j = 0; j < 8; j++)
        {
            bloc_float[i][j] *= 8;
            bloc_float[i][j] += 128.0;
            if (bloc_float[i][j] < zero)
            {
                bloc_float[i][j] = zero;
            }
            if (bloc_float[i][j] > sup)
            {
                bloc_float[i][j] = sup;
            }

            // printf("%lf, \n", matfinale[i][j]);
            matfinale[i][j] = (unsigned char)round(bloc_float[i][j]);
        }
    }
    free(bloc_float); // n'est plus utile
    Bloc *bloc_final = malloc(sizeof(Bloc));

    // verifier si malloc a reussi
    if (!bloc_final)
    {
        // printf("Erreur - malloc bloc final\n");
        free(matfinale);
        return NULL;
    }
    bloc_final->matrice = matfinale;
    return bloc_final;
}
