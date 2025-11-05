#ifndef _HEADER_H_
#define _HEADER_H_

#include "common.h"
/**
 * @brief parcours les données de l'entête de la partie APPO et les ignore.
 *
 * @param bitReader le flux de données.
 * @param image un pointeur vers l'instance image pour lever une erreur (dans le cas échéant) en faisant image->corret=0.
 */
extern void readAPP0(BitReader *bitReader, JPGImage *image);

/**
 * @brief parcours les données de l'entête de la partie commentaire et les ignore.
 *
 * @param bitReader le flux de données.
 * @param image un pointeur vers l'instance image pour lever une erreur (dans le cas échéant) en faisant image->corret=0.
 */

extern void readComment(BitReader *bitReader, JPGImage *const image);

/**
 * @brief parcours les données de l'entête de la section DQT en stockant les informations nécessaires.
 *On appelle cette fonction au début de la section DQT, ensuite elle parcours la section en stockant les tables de quantization
 dans image->tablesDQT[i] 
 * @param bitReader le flux de données.
 * @param image un pointeur vers l'instance image pour stocker les tables de quantization ou lever une erreur (dans le cas échéant) 
 * en faisant image->corret=0.
 */

extern void readDQT(BitReader *bitReader, JPGImage *const image);

/**
 * @brief parcours les données de l'entête de la section SOF en stockant les informations nécessaires.
 * 
 *On appelle cette fonction au début de la section SOF, ensuite elle parcours la section en stockant les informations (hauteur de l'image,
  largeur de l'image, nombre de composants, les facteurs horizontal et vertical de chaque composant, ... ) dans image (voir les attributs).
 *
 * @param bitReader le flux de données.
 * @param image un pointeur vers l'instance image pour stocker les informations dégagées ou lever une erreur (dans le cas échéant)
 *  en faisant image->corret=0.
 */

extern void readSOF(BitReader *bitReader, JPGImage *const image);

/**
 * @brief parcours les données de l'entête de la section DHT en stockant les informations nécessaires.
 * 
 *On appelle cette fonction au début de la section DHT, ensuite elle parcours la section en construisant une instance de 
 * HuffmanTable (voir common.h) pour chaque table de Hoffman lue, ensuite on met l 'instance dans image->tablesHuffDC[i]
 * ou dans image->tablesHuffAC[i].
 * 
 * @param bitReader le flux de données.
 * @param image un pointeur vers l'instance image pour stocker les informations dégagées (tables de Huffmman) ou lever une erreur (dans le cas échéant)
 *  en faisant image->corret=0.
 */

extern void readDHT(BitReader *bitReader, JPGImage *const image);

/**
 * @brief parcours les données de l'entête en appelant les fonctions ci-dessus
 * 
 * la fonction est appellée pour lire l'entête du fichier JPEG en en dégager les paramètres de l'image
 * la fonction effectue ce travail en appelant pour chaque sction de l'entête la fonction qui la traite
 * À la sortie de la fonction les attributs de image continnent les informations nécessaires au décodage de l'image
 * (tables huffman, tables de quantization, nombres de composants,...).
 * 
 * @param bitReader le flux de données.
 * @param image un pointeur vers l'instance image pour stocker les informations dégagées ou lever une erreur (dans le cas échéant)
 *  en faisant image->corret=0.
 */

extern void readHeader(BitReader *bitReader, JPGImage *const image);

extern void printDQT(const JPGImage *image);

extern void printSOF0(const JPGImage *image);

extern void printDHT(const JPGImage *image);

extern void printSOS(const JPGImage *image);

extern void test_readbit(BitReader *bitReader);

extern void test_readbits(BitReader *bitReader, uint8_t length);

#endif