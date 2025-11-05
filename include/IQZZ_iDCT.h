#ifndef _IQZZ_H_
#define _IQZZ_H_

#include "common.h"

typedef struct
{
    unsigned char *table_frequence;
} FrequencyBloc;

extern uint8_t min(uint8_t i, uint8_t j);

/**
 * @brief clacule la quantization inverse d'un tableau representant un bloc.
 * 
 * clacule la quantization inverse d'un tableau representant un bloc à l'aide de table_DQT.
 * 
 * @param bloc_freq un tableau de taille 64 representant le bloc sur lequel on effectue la quantization inverse.
 * @param table_DQT la table de quantization avec lequel on effectue le calcul.
 */

extern void inverse_quantization(uint16_t *bloc_freq, QuantizationTable *table_DQT);

/**
 * @brief change la representaion d'un bloc.
 * change la representaion d'un bloc (il était représenté par un tableau de taille 64) ,il devient pointé par l'attribut de la structure Bloc_16
 * la transformation est faite en respectant la méthode zig-zag.
 * 
 * @param bloc_freq un tableau de taille 64 representant le bloc.
 * @return un pointeur vers une instance de la structure Bloc_16 dont l'attribut pointe vvers une matrice 8*8 reprentant le bloc.
 */

extern Bloc_16 *zig_zag(uint16_t *bloc_freq);

/**
 * @brief calcule la DCT inverse(non optimisée) d'un Bloc (un bloc est une structure ayant comme attributs un pointeur vers une matrice 8*8).
 * 
 * @param bloc un pointeur vers un Bloc dont l'attribut est un pointeur vers une matrice 8*8.
 * @return un Bloc associé à la matrice qui contient le clacul de l'iDCT du Bloc d'entrée.
 */

extern Bloc *iDCT(Bloc_16 *bloc);

/**
 * @brief calcule la DCT inverse(optimisée) d'un Bloc (un bloc est une structure ayant comme attributs un pointeur vers une matrice 8*8).
 * 
 * @param bloc un pointeur vers un Bloc dont l'attribut est un pointeur vers une matrice 8*8.
 * @return un Bloc associé à la matrice qui contient le clacul de l'iDCT du Bloc d'entrée.
 */

extern Bloc *fast_IDCT(Bloc_16 *bloc);

#endif