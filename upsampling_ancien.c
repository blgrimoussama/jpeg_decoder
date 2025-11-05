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

        if (MCU[c])
        { // traitement de une valeur Cb

            if ((image->components_table[0]->facteur_horizontal == (image->components_table[c]->facteur_horizontal) * 2) &&
                (image->components_table[0]->facteur_vertical == image->components_table[c]->facteur_vertical))
            {
                duplique_horiz(MCU, c, image);
            }
            else if ((image->components_table[0]->facteur_horizontal == (image->components_table[c]->facteur_horizontal)) &&
                     (image->components_table[0]->facteur_vertical == (image->components_table[c]->facteur_vertical) * 2))
            {
                duplique_vertical(MCU, c, image);
            }
            else if ((image->components_table[0]->facteur_horizontal == (image->components_table[c]->facteur_horizontal) * 2) &&
                     (image->components_table[0]->facteur_vertical == (image->components_table[c]->facteur_vertical) * 2))
            {
                duplique_vertical_horizontal(MCU, c, image);
            }
        }
    }
}

void duplique_horiz(Bloc ***MCU, uint8_t comp, JPGImage *const image)
{
    // for(uint8_t i = 0; i < image->components_table[0]->facteur_vertical; i++) {
    //     MCU[comp][i + image->components_table[0]->facteur_vertical] = malloc(sizeof(Bloc));
    // }

    if (image->components_table[comp]->facteur_vertical == 2)
    {
        MCU[comp][2] = MCU[comp][1];
    }
    Bloc *tmp = malloc(sizeof(Bloc));

    // verifier si malloc a reussi
    if (!tmp)
    {
        printf("Erreur - malloc tmp\n");
        image->correct = false;
        return;
    }
    tmp->matrice = malloc(8 * sizeof(unsigned char[8]));
    // verifier si malloc a reussi
    if (!tmp->matrice)
    {
        printf("Erreur - malloc matrice tmp\n");
        free(tmp);
        image->correct = false;
        return;
    }
    for (uint8_t i = 0; i < 8; i++)
    {
        for (uint8_t j = 0; j < 8; j++)
        {
            tmp->matrice[i][j] = MCU[comp][0]->matrice[i][j / 2];
        }
    }
    Bloc *tmp1 = malloc(sizeof(Bloc));

    // verifier si malloc a reussi
    if (!tmp1)
    {
        printf("Erreur - malloc tmp1\n");
        free_bloc(tmp);
        image->correct = false;
        return;
    }
    tmp1->matrice = malloc(8 * sizeof(unsigned char[8]));
    // verifier si malloc a reussi
    if (!tmp1->matrice)
    {
        printf("Erreur - malloc matrice tmp1\n");
        free_bloc(tmp);
        free(tmp1);
        image->correct = false;
        return;
    }
    for (uint8_t i = 0; i < 8; i++)
    {
        for (uint8_t j = 0; j < 8; j++)
        {
            tmp1->matrice[i][j] = MCU[comp][0]->matrice[i][j / 2 + 4];
        }
    }
    // MCU[comp][0] = tmp;

    copy_bloc(MCU[comp][0], tmp);
    free_bloc(tmp);
    if (image->components_table[comp]->facteur_horizontal == 2)
    {
        copy_bloc(MCU[comp][1], tmp1);
        free_bloc(tmp1);
    }
    else
    {
        MCU[comp][1] = tmp1;
    }

    // MCU[comp][1] = tmp1;
    if (image->components_table[comp]->facteur_vertical == 2)
    {
        Bloc *tmp2 = malloc(sizeof(Bloc));

        // verifier si malloc a reussi
        if (!tmp2)
        {
            printf("Erreur - malloc tmp2\n");
            image->correct = false;
            return;
        }
        tmp2->matrice = malloc(8 * sizeof(unsigned char[8]));
        // verifier si malloc a reussi
        if (!tmp2->matrice)
        {
            printf("Erreur - malloc matrice tmp2\n");
            free(tmp2);
            image->correct = false;
            return;
        }
        for (uint8_t i = 0; i < 8; i++)
        {
            for (uint8_t j = 0; j < 8; j++)
            {
                tmp2->matrice[i][j] = MCU[comp][2]->matrice[i][j / 2];
            }
        }
        Bloc *tmp3 = malloc(sizeof(Bloc));

        // verifier si malloc a reussi
        if (!tmp3)
        {
            printf("Erreur - malloc tmp3\n");
            free_bloc(tmp2);
            image->correct = false;
            return;
        }
        tmp3->matrice = malloc(8 * sizeof(unsigned char[8]));
        // verifier si malloc a reussi
        if (!tmp3->matrice)
        {
            printf("Erreur - malloc matrice tmp3\n");
            free_bloc(tmp2);
            free(tmp3);
            image->correct = false;
            return;
        }
        for (uint8_t i = 0; i < 8; i++)
        {
            for (uint8_t j = 0; j < 8; j++)
            {
                tmp3->matrice[i][j] = MCU[comp][2]->matrice[i][j / 2 + 4];
            }
        }

        copy_bloc(MCU[comp][2], tmp2);
        free_bloc(tmp2);
        MCU[comp][3] = tmp3;
    }
}

void duplique_vertical(Bloc ***MCU, uint8_t comp, JPGImage *const image)
{

    // for (uint8_t i = 0; i < image->components_table[0]->facteur_horizontal; i++) {
    //     MCU[comp][i + image->components_table[0]->facteur_horizontal] = malloc(sizeof(Bloc));
    // }

    Bloc *tmp = malloc(sizeof(Bloc));

    // verifier si malloc a reussi
    if (!tmp)
    {
        printf("Erreur - malloc tmp\n");
        image->correct = false;
        return;
    }
    tmp->matrice = malloc(8 * sizeof(unsigned char[8]));
    // verifier si malloc a reussi
    if (!tmp->matrice)
    {
        printf("Erreur - malloc matrice tmp\n");
        free(tmp);
        image->correct = false;
        return;
    }
    for (uint8_t i = 0; i < 8; i++)
    {
        for (uint8_t j = 0; j < 8; j++)
        {
            // MCU[comp][0]->matrice[i][j] = matrice_temp[i / 2][j];
            tmp->matrice[i][j] = MCU[comp][0]->matrice[i / 2][j];
        }
    }
    Bloc *tmp1 = malloc(sizeof(Bloc));
    // verifier si malloc a reussi
    if (!tmp1)
    {
        printf("Erreur - malloc tmp1\n");
        free_bloc(tmp);
        image->correct = false;
        return;
    }
    tmp1->matrice = malloc(8 * sizeof(unsigned char[8]));
    // verifier si malloc a reussi
    if (!tmp1->matrice)
    {
        printf("Erreur - malloc matrice tmp1\n");
        free_bloc(tmp);
        free(tmp1);
        image->correct = false;
        return;
    }
    for (uint8_t i = 0; i < 8; i++)
    {
        for (uint8_t j = 0; j < 8; j++)
        {
            // MCU[comp][1]->matrice[i][j] = matrice_temp[i / 2 + 4][j];
            tmp1->matrice[i][j] = MCU[comp][0]->matrice[i / 2 + 4][j];
        }
    }
    copy_bloc(MCU[comp][0], tmp);
    free_bloc(tmp);
    if (image->components_table[comp]->facteur_horizontal == 2)
    {
        // MCU[comp][0] = tmp;
        MCU[comp][2] = tmp1;
        // copy_bloc(MCU[comp][2], tmp1);
    }
    else if (image->components_table[comp]->facteur_horizontal == 1)
    {
        // free(MCU[comp][0]->matrice);
        // free(MCU[comp][0])
        // MCU[comp][0] = tmp;
        MCU[comp][1] = tmp1;
        // copy_bloc(MCU[comp][1], tmp1);
    }
    // else {
    //     free(tmp->matrice);
    //     free(tmp);
    //     free(tmp1->matrice);
    //     free(tmp1);
    // }

    if (image->components_table[comp]->facteur_horizontal == 2)
    {
        Bloc *tmp2 = malloc(sizeof(Bloc));

        // verifier si malloc a reussi
        if (!tmp2)
        {
            printf("Erreur - malloc tmp2\n");
            image->correct = false;
            return;
        }
        tmp2->matrice = malloc(8 * sizeof(unsigned char[8]));
        // verifier si malloc a reussi
        if (!tmp2->matrice)
        {
            printf("Erreur - malloc matrice tmp2\n");
            free(tmp2);
            image->correct = false;
            return;
        }
        for (uint8_t i = 0; i < 8; i++)
        {
            for (uint8_t j = 0; j < 8; j++)
            {
                tmp2->matrice[i][j] = MCU[comp][1]->matrice[i / 2][j];
            }
        }
        Bloc *tmp3 = malloc(sizeof(Bloc));
        // verifier si malloc a reussi
        if (!tmp3)
        {
            printf("Erreur - malloc tmp3\n");
            free_bloc(tmp2);
            image->correct = false;
            return;
        }
        tmp3->matrice = malloc(8 * sizeof(unsigned char[8]));
        // verifier si malloc a reussi
        if (!tmp3->matrice)
        {
            printf("Erreur - malloc matrice tmp3\n");
            free_bloc(tmp2);
            free(tmp3);
            image->correct = false;
            return;
        }
        for (uint8_t i = 0; i < 8; i++)
        {
            for (uint8_t j = 0; j < 8; j++)
            {
                tmp3->matrice[i][j] = MCU[comp][1]->matrice[i / 2 + 4][j];
            }
        }
        copy_bloc(MCU[comp][1], tmp2);
        free_bloc(tmp2);
        MCU[comp][3] = tmp3;
    }
}

void duplique_vertical_horizontal(Bloc ***MCU, uint8_t comp, JPGImage *const image)
{
    uint8_t horiz = image->components_table[comp]->facteur_horizontal;
    // uint8_t vertic = image->components_table[comp]->facteur_vertical;

    duplique_horiz(MCU, comp, image);
    image->components_table[comp]->facteur_horizontal = image->components_table[comp]->facteur_horizontal * 2;
    duplique_vertical(MCU, comp, image);
    // image->components_table[comp]->facteur_horizontal = image->components_table[comp]->facteur_horizontal / 2;
    image->components_table[comp]->facteur_horizontal = horiz;
}
