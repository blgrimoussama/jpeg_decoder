#ifndef _HUFF_H_
#define _HUFF_H_

#include "common.h"
/**
 * @brief remplie le tableau huffmantable->codes
 *
 * La fonction est appellée après la lecture d'entete et remplissage des deux tableaux huffmantable->longueur_symboles
 * et huffmantable->symboles et calcule les codes huffmann correspendant à chaque symbole
 * de façon que le code du symbole[i] et codes[i]
 *
 * @param huffmantable la table de Hufffman pour laquelle on veut remplire l'attribut codes.
 */
extern void generation_codes(HuffmanTable *huffmantable);

/**
 * @brief decode le prochain symbole dans le bit stream
 *
 * La fonction lit le bit stream bit par bit en vérifiant le tableau huffmantable->codes, si on a une correspondence
 * la fonction retourne le symbole lue décodée
 *
 * @param bitReader le flux de données
 * @param huffmantable la table de Hufffman avec laquelle on fait le décodage.
 * @return le symbole décodé
 */

extern unsigned char Magnitude(BitReader *bitReader, HuffmanTable *huffmantable);

/**
 * @brief repmlie le block suivant par les symboles décodés
 *
 * La fonction lit le bitsream et à l'aide de la fonction Magnitude, elle remplie le bloc suivant
 * par les symboles lus
 *
 * @param bitReader le flux de données
 * @param huffmantableAC la table de Hufffman avec laquelle on fait le décodage pour les coefficient AC.
 * @param huffmantableDC la table de Hufffman avec laquelle on fait le décodage pour les coefficient DC.
 * @param block le block qu'on remplira de taille 64.abort
 * @param previousDC la valeur précédente de DC.
 */

extern int Decode_huffman(BitReader *bitReader, HuffmanTable *huffmantableAC,
                          HuffmanTable *huffmantableDC, uint16_t *block,
                          uint16_t *previousDC);

#endif