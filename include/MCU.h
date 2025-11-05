#ifndef _MCU_H_
#define _MCU_H_

#include "common.h"

/**
 * @brief construit la MCU suivante an effectuant les operations Décodage jusqu'à iDCT.
 *
 * lie le bitstream en decodant, zig-zagant, effectuant iDCT sur les blocs nécessaires pour construire la MCU suivante.
 *
 * @param bitReader le flux de données.
 * @param image un pointeur vers une instance de la structure image.
 * @return Bloc*** que nous utilisons pour représenter une MCU
 */

extern Bloc ***decoupage_mcu(BitReader *bitReader, JPGImage *const image);

/**
 * @brief libère la mémoire allouée pour la MCU.
 *
 * @param MCU un tableau de pointeurs vers des blocs.
 * @param image un pointeur vers une instance de la structure image.
 * @param free_blocs un booléen indiquant si les blocs doivent être libérés ou non.
 */

extern void free_mcu(Bloc ***MCU, JPGImage *const image, bool free_blocs);

#endif