#include "IQZZ_iDCT.h"

void inverse_quantization(uint16_t *table_frequence, QuantizationTable *table_DQT)
{
    for (uint8_t i = 0; i < 64; i++)
    {
        // printf("%X * %X\n", table_frequence[i], table_DQT->table[i]);
        table_frequence[i] *= table_DQT->table[i];
    }
}

uint8_t min(uint8_t i, uint8_t j)
{
    return i < j ? i : j;
}

Bloc_16 *zig_zag(uint16_t *bloc_freq)
{
    uint8_t n = 8;
    int8_t x = 0;
    int8_t y = 0;

    uint16_t (*matrice)[8] = malloc(sizeof(uint16_t[8][8]));

    // verifier si malloc a reussi
    if (!matrice)
        return NULL;

    uint16_t *idx = bloc_freq;

    for (int i = 0; i < 2 * n - 1; i++)
    {
        if (i % 2)
        {                      // impair -> diagonale inverse ascendante
            y = min(i, n - 1); // faut pas depasser l'extremite basse
            x = i - y;
            while (y >= 0 && x < n)
            { // faut pas depasser les extremites
                matrice[x][y] = *idx;
                // printf(" %d ", matrice[x][y]);
                // printf("%d", x);
                // printf(" %d\n", y);
                idx++;
                y--;
                x++;
            }
        }
        else
        {                      // diagonale inverse descendante
            x = min(i, n - 1); // pair -> faut pas depasser l'extremite gauche
            y = i - x;
            while (x >= 0 && y < n)
            { // faut pas depasser les extremites
                matrice[x][y] = *idx;
                // printf(" %d ", matrice[x][y]);
                // printf(" %d", x);
                // printf(" %d\n", y);
                idx++;
                x--;
                y++;
            }
        }
    }
    Bloc_16 *bloc = malloc(sizeof(Bloc_16));

    // verifier si malloc a reussi
    if (!bloc)
    {
        free(matrice);
        return NULL;
    }
    bloc->matrice = matrice;
    return bloc;
}