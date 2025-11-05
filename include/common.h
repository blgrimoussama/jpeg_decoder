#ifndef _COMMON_H_
#define _COMMON_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define EXIT_PENDING 2

#define FF 0xFF
#define LOW 0x0F
#define HIGH 0xF0
#define SOI 0xD8
#define APP0 0xE0
#define COM 0xFE
#define DQT 0xDB
#define SOF0 0xC0
#define DHT 0xC4
#define SOS 0xDA
#define EOI 0xD9

/**
 * @brief Structure permettant la lecture bit à bit dans un fichier.
 *
 * Cette structure est utilisée pour gérer la lecture séquentielle de bits à partir d’un fichier binaire.
 * Elle maintient un pointeur vers le fichier ouvert, l’octet actuellement lu, et la position actuelle du bit dans cet octet.
 */

typedef struct
{
    FILE *file;
    uint8_t nextByte; // octet en train de lire
    uint8_t nextBit;  // on est dans quel bit de l'octet
} BitReader;

/**
 * @brief Structure représentant une table de Quantization .
 *
 * Cette structure contient l'indice de la table de quantization ainsi
 * que la table qui est de taille 64
 */

typedef struct
{
    uint8_t indice;
    unsigned char *table;
} QuantizationTable;

/**
 * @brief Structure représentant une table de Huffman .
 *
 * Cette structure contient l'indice de la table de Hufffman ainsi
 * qu'un booléen determinant à quels coefficients elle corresponts,
 * 
 * Un tableau longueurs_symboles tel que longueurs_symboles[i] contient 
 * le nombre de symboles de longueur i.
 * Un tableau symboles contenant les symboles lue lors du parcours 
 * de l'entete . 
 * Un tableau codes qui contient le code de chaque symboles codes[i] est le code
 * de symboles[i].
 */

typedef struct
{
    uint8_t indice;
    bool AC;
    unsigned char *longeurs_symboles;
    unsigned char *symboles;
    unsigned int *codes;
} HuffmanTable;

/**
 * @brief Structure représentant une matrice (bloc) 8*8 de type uint16_t .
 *
 * Cette structure contient un pointeur qui pointe vers un tableau uint16_t 8*8 
 */

typedef struct
{
    uint16_t (*matrice)[8];
} Bloc_16;

/**
 * @brief Structure représentant une matrice (bloc) 8*8 de type uint16_t.
 *
 * Cette structure contient un pointeur qui pointe vers un tableau unsigned char 8*8 
 */

typedef struct
{
    unsigned char (*matrice)[8];
} Bloc;

/**
 * @brief Structure regroupant les informations que possède un composant (Y, Cb, Cr) .
 *
 * comp_id: l'identifiant du composant.
 * facteur horizontal : combien de bloc de ce composant existe dans une MCU horizontalement.
 * facteur vertical : combien de bloc de ce composant existe dans une MCU verticalement.
 * tq_id : l'indice de la table de quantization à utiliser pour les blocs de ce composants.
 * huffmanAC_table_id : l'indice de la table de Huffman AC à utiliser pour les blocs de ce composants.
 * huffmanDC_table_id : l'indice de la table de Huffman DC à utiliser pour les blocs de ce composants.
 * previousDC : le coefficient DC trouvé dans le bloc du composant précédent.
 */
typedef struct
{
    uint8_t comp_id;
    uint8_t facteur_horizontal;
    uint8_t facteur_vertical;
    uint8_t tq_id;
    uint8_t huffmanAC_table_id;
    uint8_t huffmanDC_table_id;
    uint16_t previousDC;
} Composant;

/**
 * @brief Structure regroupant toutes les informations de l'image encodée .
 *
 * correct: booléen disant si on a pas d'erreur jusqu'au point t de l'execution (si on trouve une erreur on le met à
 * False et on quitte l'execution à la prochaine verification).
 * tablesDQT : tableau de tables de quantization dégagées de l'entete.
 * hauteur : hauteur de l'image en pixels.
 * largeur : largeur de l'image en pixels.
 * nombre_de_composants : nombre de composants de l'image souvent 1 ou 3.
 * huffmanAC_table_id : l'indice de la table de Huffman AC à utiliser pour les blocs de ce composants.
 * huffmanDC_table_id : l'indice de la table de Huffman DC à utiliser pour les blocs de ce composants.
 * tablesHuffDC: Tableau de tables de huffman des coefficients DC.
 * tablesHuffAC : Tableau de tables de huffman des coefficients AC.
 * 
 * ColorYBlocs : Une matrice dont le nombre de lignes est le nombres de blocs en hauteur de l'image 
 * et le nombre de colonnes est le nombre de blocs en largeur de l'image. Chaque élément de la matrice est 
 * un pointeur vers une une structure Bloc dont l'attribut est la matrice 8*8 qui represente le bloc à cete position 
 * et contient les coefficients Y après tout traitement. 
 * ColorCbBlocs : meme chose que ColorYBlocs mais la matrice contient les coefficients Cb.
 * ColorCbBlocs : meme chose que ColorYBlocs mais la matrice contient les coefficients Cr.
 * ColorRBlocs : meme chose que ColorYBlocs mais la matrice contient les valeurs RED du pixel
 * ColorGBlocs : meme chose que ColorYBlocs mais la matrice contient les valeurs GREEN du pixel
 * ColorBBlocs : meme chose que ColorYBlocs mais la matrice contient les valeurs BLUE du pixel
 */

typedef struct
{
    char *filename;
    bool correct;
    QuantizationTable *tablesDQT[4];
    uint16_t hauteur;
    uint16_t largeur;
    uint8_t nombre_de_composants;
    Composant *components_table[3];
    HuffmanTable *tablesHuffDC[4];
    HuffmanTable *tablesHuffAC[4];
    Bloc ***ColorYBlocs;
    Bloc ***ColorCbBlocs;
    Bloc ***ColorCrBlocs;
    Bloc ***ColorRBlocs;
    Bloc ***ColorGBlocs;
    Bloc ***ColorBBlocs;
} JPGImage;

/**
 * @brief Fonction libérant un pointeur vers une instance de la structure Bloc_16.
 *
 * @param bloc .
 */
extern void free_bloc_16(Bloc_16 *bloc);

/**
 * @brief Fonction libérant un pointeur vers une instance de la structure Bloc.
 *
 * @param bloc .
 */

extern void free_bloc(Bloc *bloc);

/**
 * @brief Fonction libérant colorsBlocs.
 *
 * @param colorsBlocs le triple pointeur à libérer .
 * @param rows nombre de blocs en hauteur de l'image
 * @param columns nombre de blocs en largeur de l'image.
 */

extern void free_color_component(Bloc ***colorBlocs, uint16_t rows, uint16_t columns);

/**
 * @brief Fonction libérant les tables de Huffman dans le tableau tablesHuff .
 *
 * @param tablesHuff tableau contenant les tables de Huffman .
 */

extern void free_Huffman_table(HuffmanTable *tablesHuff[4]);

/**
 * @brief Fonction libérant un pointeur vers une instance de la structure JPGImage .
 *
 * @param image le pointeur à libérer .
 */

extern void free_image(JPGImage *const image);

/**
 * @brief Fonction vérifiant si la chaine pointée par str finit par le suffixe pointée par suffix.
 *
 * @param str pointeur vers la chaine de charactère.
 * @param sufffix pointeur vers le suffix.
 * @return True s'il est suffixe False sinon.
 */

extern bool endsWith(const char *str, const char *suffix);

/**
 * @brief fonction permet d'initialiser une instance de la structure bitREader
 * 
 *Cette fonction crée une instance de la structure bitReader en initilisant bitReader->file à image->filename
 * et les autres attributs par des 0.
 * 
 * @param image pointeur vers une instance de la structure image.
 * @return un pointeur vers  l'instance BitReader initialisée.
 */

extern BitReader *createBitReader(JPGImage *const image);

/**
 * @brief Fonction libérant le pointeur vers bitReader.
 *
 * Cette fonction ferme le fichier au qui pointe bitReader->filename et libère bitReader
 * @param bitReader flux de données.
 */

extern void destroyBitReader(BitReader *bitReader);

/**
 * @brief Fonction vérifiant s'il y a encore des données dans le fichier.
 *
 * Cette fonction ferme le fichier au qui pointe bitReader->filename et libère bitReader
 * @param bitReader flux de données.
 * @return 1 si on a encore des données à lire 0 sinon
 * 
 */

extern int hasBits(BitReader *bitReader);

/**
 * @brief fonction lisant un octet du flux et le retourne .
 *
 * @param bitReader flux de données
 * @return un entier non signé sur un octet representant l'octet lu 
 */

extern int16_t readByte(BitReader *bitReader);

/**
 * @brief fonction lisant deux octet du flux et les retourne .
 *
 * @param bitReader flux de données
 * @return un entier non signé sur deux octets representant les deux octets lus 
 */

extern int32_t readHalf(BitReader *bitReader);

/**
 * @brief fonction lisant un bit du flux et le retourne .
 *
 * @param bitReader flux de données
 * @return un entier non signé sur un octet representant le bit lu 
 */

extern int8_t readBit(BitReader *bitReader);

/**
 * @brief fonction lisant un "length" bits du flux et les retourne .
 *
 * @param bitReader flux de données
 * @return un entier non signé sur deux octets representant les bits lus 
 */

extern int32_t readBits(BitReader *bitReadern, uint8_t length);

#endif