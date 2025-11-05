#include "Upsampling.h"

void copy_bloc(Bloc *bloc1, Bloc *bloc2)
{
    if (bloc1 && bloc1->matrice)
    {
        for (uint8_t i = 0; i < 8; i++)
        {
            for (uint8_t j = 0; j < 8; j++)
            {
                bloc1->matrice[i][j] = bloc2->matrice[i][j];
            }
        }
    }
    else
    {
        bloc1 = bloc2;
    }
}

void upsampling(Bloc ***MCU, JPGImage *const image)
{
    // c = 1 pour Cb
    // c = 2 pour Cr
    for (uint8_t c = 1; c < 3; c++)
    {
        uint8_t h = image->components_table[0]->facteur_horizontal;
        uint8_t h_i = image->components_table[c]->facteur_horizontal;

        uint8_t v = image->components_table[0]->facteur_vertical;
        uint8_t v_i = image->components_table[c]->facteur_vertical;
        if (MCU[c] && (h_i != h || v_i != v))
        {
            duplique(MCU, c, image);
        }
    }
}

void duplique(Bloc ***MCU, uint8_t comp, JPGImage *const image)
{
    uint8_t h = image->components_table[0]->facteur_horizontal;
    uint8_t h_i = image->components_table[comp]->facteur_horizontal;

    uint8_t v = image->components_table[0]->facteur_vertical;
    uint8_t v_i = image->components_table[comp]->facteur_vertical;

    uint8_t facteur_agrandissement_h = h / h_i;
    uint8_t facteur_agrandissement_v = v / v_i;
    // printf("facteur_agrandissement_h = %d\n", facteur_agrandissement_h);
    // printf("facteur_agrandissement_v = %d\n", facteur_agrandissement_v);
    Bloc *les_tmps[h * v];
    uint8_t q_global = 0;
    for (uint8_t l = 0; l < v; l++)
    {
        uint8_t p = 0;
        for (uint8_t k = 0; k < h; k++)
        {
            Bloc *tmp = malloc(sizeof(Bloc));

            // verifier si malloc a reussi
            if (!tmp)
            {
                printf("Erreur - malloc tmp\n");
                for (uint8_t j = 0; j < l * h + k; j++)
                {
                    free_bloc(les_tmps[j]);
                }
                image->correct = false;
                return;
            }
            tmp->matrice = malloc(8 * sizeof(unsigned char[8]));
            // verifier si malloc a reussi
            if (!tmp->matrice)
            {
                printf("Erreur - malloc matrice tmp\n");
                for (uint8_t j = 0; j < l * h + k; j++)
                {
                    free_bloc(les_tmps[j]);
                }
                free(tmp);
                image->correct = false;
                return;
            }
            for (uint8_t j = 0; j < 8; j++)
            {
                uint8_t q = q_global;
                for (uint8_t i = 0; i < 8; i++)
                {
                    uint8_t indice_h = p / facteur_agrandissement_h;
                    uint8_t indice_v = q / facteur_agrandissement_v;
                    tmp->matrice[i][j] = MCU[comp][indice_v / 8 * h + indice_h / 8]->matrice[indice_v % 8][indice_h % 8];
                    q++;
                }
                p++;
            }
            les_tmps[l * h + k] = tmp;
        }
        q_global += 8;
    }
    for (uint8_t k = 0; k < h_i * v_i; k++)
    {
        free_bloc(MCU[comp][k]);
    }
    for (uint8_t k = 0; k < h * v; k++)
    {
        MCU[comp][k] = les_tmps[k];
    }
}