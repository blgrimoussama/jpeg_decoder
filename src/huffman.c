#include "huffman.h"

void generation_codes(HuffmanTable *huffmantable)
{
    // genere les codes de huffman
    uint16_t code = 0;
    uint16_t index = 0;
    unsigned char somme = 0;
    for (uint8_t i = 0; i < 16; i++)
    {
        somme += huffmantable->longeurs_symboles[i];
    }
    huffmantable->codes = malloc(somme * sizeof(unsigned int));

    // verifier si malloc a reussi
    if (!huffmantable->codes)
    {
        printf("Erreur - malloc codes huffman\n");
        return;
    }

    for (uint8_t i = 0; i < 16; i++)
    {
        uint16_t count = huffmantable->longeurs_symboles[i];
        for (uint8_t j = 0; j < count; j++)
        {
            huffmantable->codes[index] = code;
            index++;
            code++;
        }
        code <<= 1;
    }
}

//------DC------
// Chercher le coeff de magnitude dans le bit stream
// il faut lire et comparer au codes de l'arbre
// Car les magnitudes sont codes avec huffman

unsigned char Magnitude(BitReader *bitReader, HuffmanTable *huffmantable)
{

    uint16_t current_code = 0;
    uint16_t index_code = 0;
    for (uint8_t i = 0; i < 16; i++)
    {
        uint16_t count = huffmantable->longeurs_symboles[i];
        int8_t bit_courant = readBit(bitReader);
        // printf("%d", bit_courant);
        if (bit_courant == -1)
        {
            return -1;
        }
        current_code = (current_code << 1) | bit_courant;

        for (uint8_t j = 0; j < count; j++)
        {
            if (current_code == huffmantable->codes[index_code])
            {
                return huffmantable->symboles[index_code];
            }
            index_code++;
        }
    }
    return -1;
}

int Decode_huffman(BitReader *bitReader, HuffmanTable *huffmantableAC, HuffmanTable *huffmantableDC, uint16_t *block, uint16_t *previousDC)
{
    unsigned char length = Magnitude(bitReader, huffmantableDC);
    // printf("%X / ", length);
    if (length > 11)
    {
        printf("ERROR : longueur DC invalide");
        return -1;
    }
    uint16_t coefficient_DC = readBits(bitReader, length);
    if (coefficient_DC < (1 << (length - 1)))
    {
        // cas de la premiere moitie des elements d'une magnitude length
        // negatif dans ce cas il faut appliquer la transformation dessous
        // si length == 0 ? (DC = 0)
        coefficient_DC -= (1 << length) - 1;
    }
    block[0] = coefficient_DC + *previousDC;
    *previousDC = block[0];
    //------AC------
    uint8_t i = 1;
    while (i < 64)
    {
        unsigned char symbol = Magnitude(bitReader, huffmantableAC);
        // printf("%X ", symbol);
        if (symbol == 0x00)
        { // le reste des coefficients sont nuls
            while (i < 64)
            {
                block[i] = 0;
                i++;
            }
            return EXIT_SUCCESS;
        }

        if (symbol == 0xF0)
        { // 16 coefficients nuls
            uint8_t j = 0;
            while (j < 16 && i < 64)
            {
                block[i] = 0;
                i++;
                j++;
            }
            continue;
        }

        unsigned char nombre_zeros = symbol >> 4;
        unsigned char longueur_coeff = symbol & 0x0F;

        if (longueur_coeff > 10)
        {
            printf("Error Decodage Huff (AC): longueur AC invalide");
            return -1;
        }
        uint8_t j = 0;
        while (j < nombre_zeros && i < 64)
        {
            block[i] = 0;
            i++;
            j++;
        }
        uint16_t coefficient_AC = readBits(bitReader, longueur_coeff);

        if (coefficient_AC < (1 << (longueur_coeff - 1)))
        {
            coefficient_AC -= (1 << longueur_coeff) - 1;
        }
        block[i] = coefficient_AC;
        i++;
    }
    return -1;
}