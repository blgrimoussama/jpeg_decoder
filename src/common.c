#include "common.h"

void free_bloc_16(Bloc_16 *bloc)
{
    free(bloc->matrice);
    free(bloc);
}

void free_bloc(Bloc *bloc)
{
    free(bloc->matrice);
    free(bloc);
}

void free_color_component(Bloc ***colorBlocs, uint16_t rows, uint16_t columns)
{
    if (colorBlocs)
    {
        for (uint16_t i = 0; i < rows; i++)
        {
            if (colorBlocs[i])
            {
                for (uint16_t j = 0; j < columns; j++)
                {
                    free_bloc(colorBlocs[i][j]);
                }
            }
            free(colorBlocs[i]);
        }
    }
    free(colorBlocs);
}

void free_Huffman_table(HuffmanTable *tablesHuff[4])
{
    for (uint8_t i = 0; i < 4; i++)
    {
        if (tablesHuff[i])
        {
            free(tablesHuff[i]->longeurs_symboles);
            free(tablesHuff[i]->symboles);
            free(tablesHuff[i]->codes);
        }
        free(tablesHuff[i]);
    }
}

void free_image(JPGImage *const image)
{
    // TODO

    // Free Quantization Tables
    // if (image->tablesDQT)
    // {
    for (uint8_t i = 0; i < 4; i++)
    {
        if (image->tablesDQT[i])
        {
            free(image->tablesDQT[i]->table);
        }
        free(image->tablesDQT[i]);
    }
    // }

    // Free Huffman Tables
    // if (image->tablesHuffAC)
    free_Huffman_table(image->tablesHuffAC);
    // if (image->tablesHuffDC)
    free_Huffman_table(image->tablesHuffDC);

    // Free Components table
    int16_t mcu_largeur;
    int16_t mcu_hauteur;
    if (image->components_table[0])
    {
        mcu_largeur = (image->components_table[0]->facteur_horizontal);
        mcu_hauteur = (image->components_table[0]->facteur_vertical);
    }
    else
    {
        mcu_largeur = -1;
        mcu_hauteur = -1;
    }

    for (uint8_t i = 0; i < image->nombre_de_composants; i++)
    {
        if (image->components_table[i])
        {
            free(image->components_table[i]);
        }
    }

    // Free blocs
    if (mcu_largeur != -1 && mcu_hauteur != -1)
    {
        uint16_t rows = (image->hauteur + 7) / 8;
        uint16_t columns = (image->largeur + 7) / 8;

        uint16_t nbr_mcu_rows = (rows + mcu_hauteur - 1) / mcu_hauteur;
        uint16_t nbr_mcu_columns = (columns + mcu_largeur - 1) / mcu_largeur;

        uint16_t rows_hyp = nbr_mcu_rows * mcu_hauteur;
        uint16_t columns_hyp = nbr_mcu_columns * mcu_largeur;

        uint8_t Noir_et_blanc = image->nombre_de_composants == 3 ? 0 : 1;

        free_color_component(image->ColorYBlocs, rows_hyp, columns_hyp);
        if (!Noir_et_blanc)
        {
            free_color_component(image->ColorCbBlocs, rows_hyp, columns_hyp);
            free_color_component(image->ColorCrBlocs, rows_hyp, columns_hyp);
            free_color_component(image->ColorRBlocs, rows, columns);
            free_color_component(image->ColorGBlocs, rows, columns);
            free_color_component(image->ColorBBlocs, rows, columns);
        }
    }
}

bool endsWith(const char *str, const char *suffix)
{
    size_t str_len = strlen(str);
    size_t suffix_len = strlen(suffix);

    if (suffix_len > str_len)
        return false;

    return strcmp(str + str_len - suffix_len, suffix) == 0;
}

BitReader *createBitReader(JPGImage *const image)
{

    BitReader *bitReader = malloc(sizeof(BitReader));
    if (!bitReader)
        return NULL;

    if (!endsWith(image->filename, ".jpg") && !endsWith(image->filename, ".jpeg"))
    {
        fprintf(stderr, "Erreur d'extension: fichier.jpeg ou fichier.jpg\n");
        free(bitReader);
        return NULL;
    }

    bitReader->file = fopen(image->filename, "rb");
    bitReader->nextByte = 0;
    bitReader->nextBit = 0;

    if (!bitReader->file)
    {
        perror("Error opening file");
        free(bitReader);
        return NULL;
    }
    return bitReader;
}

void destroyBitReader(BitReader *bitReader)
{
    if (bitReader)
    {
        if (bitReader->file)
            fclose(bitReader->file);
        free(bitReader);
    }
}

int hasBits(BitReader *bitReader)
{
    return bitReader->file && !feof(bitReader->file);
}

int8_t readBit(BitReader *bitReader)
{
    // lit un seul bit
    if (bitReader->nextBit == 0)
    {
        if (!hasBits(bitReader))
        {
            return -1;
        }
        bitReader->nextByte = fgetc(bitReader->file);
        if (bitReader->nextByte == 0xFF)
        {
            uint8_t next = readByte(bitReader);
            if (next != 0x00)
            {
                ungetc(next, bitReader->file);
            }
        }
    }
    uint8_t bit = (bitReader->nextByte >> (7 - bitReader->nextBit)) & 1;
    bitReader->nextBit = (bitReader->nextBit + 1) % 8;
    return bit;
}

int32_t readBits(BitReader *bitReader, uint8_t length)
{
    uint16_t bits = 0;
    for (uint8_t i = 0; i < length; i++)
    {
        int8_t bit = readBit(bitReader);
        if (bit == -1)
        {
            bits = -1;
            break;
        }
        bits = (bits << 1) | bit;
    }
    return bits;
}

int16_t readByte(BitReader *bitReader)
{
    if (!hasBits(bitReader))
    {
        return -1;
    }
    bitReader->nextBit = 0;
    return (uint8_t)fgetc(bitReader->file);
}

int32_t readHalf(BitReader *bitReader)
{
    if (!hasBits(bitReader))
    {
        return -1;
    }
    bitReader->nextBit = 0;
    uint8_t high = fgetc(bitReader->file);
    if (!hasBits(bitReader))
    {
        return -1;
    }
    uint8_t low = fgetc(bitReader->file);
    return (high << 8) | low;
}