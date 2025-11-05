#ifndef _UPSAMPLING_H_
#define _UPSAMPLING_H_

#include "common.h"
/**
 * @brief Verifie le type d'upsamling à faire et le fait grace aux fonction duplique_horiz(),duplique_vertical(), duplique_vertical_horizontal.
 *
 * @param MCU La MCU sur laquelle on effectue l'upsampling.
 * @param un pointeur vers la structure image pour lire les informations liées à l'échantillonnage.
 */
void upsampling(Bloc ***MCU, JPGImage *const image);

/**
 * @brief Fonction qui duplique les blocs de la MCU pour faire l'upsampling (Generalisation).
 *
 * On fait l'upsamling du composant comp (1, Cb) (2, Cr) dans le cas d'un upsamling horizontal et vertical.
 *
 * @param MCU La MCU sur laquelle on effectue l'upsampling.
 * @param comp le composant de la MCU q'on sur-echantillone, vaut 1 pour Cb et 2 Cr.
 * @param image un pointeur vers la structure image pour lire les informations liées à l'échantillonnage.
 */
void duplique(Bloc ***MCU, uint8_t comp, JPGImage *const image);

/**
 * @brief efffectue l'upsamling dans le cas d'un upsambling horizontal.
 *
 * On fait l'upsamling du composant comp (1, Cb) (2, Cr) dans le cas d'un upsamling horizontal
 *
 * @param MCU La MCU sur laquelle on effectue l'upsampling.
 * @param comp le composant de la MCU q'on sur-echantillone, vaut 1 pour Cb et 2 Cr.
 * @param image un pointeur vers la structure image pour lire les informations liées à l'échantillonnage.
 */

void duplique_horiz(Bloc ***MCU, uint8_t comp, JPGImage *const image);

/**
 * @brief efffectue l'upsamling dans le cas d'un upsambling vertical.
 *
 * On fait l'upsamling du composant comp (1, Cb) (2, Cr) dans le cas d'un upsamling horizontal.
 *
 * @param MCU La MCU sur laquelle on effectue l'upsampling.
 * @param comp le composant de la MCU q'on sur-echantillone, vaut 1 pour Cb et 2 Cr.
 * @param image un pointeur vers la structure image pour lire les informations liées à l'échantillonnage.
 */

void duplique_vertical(Bloc ***MCU, uint8_t comp, JPGImage *const image);

/**
 * @brief efffectue l'upsamling dans le cas d'un upsambling horizontal et vertical.
 *
 * On fait l'upsamling du composant comp (1, Cb) (2, Cr) dans le cas d'un upsamling horizontalet vertical.
 * Cet upsamling se fait en appelant successivamant les deux matirces ci dessus (en faisant un upsampling horizontal puis
 * vertical).
 *
 * @param MCU La MCU sur laquelle on effectue l'upsampling.
 * @param comp le composant de la MCU q'on sur-echantillone, vaut 1 pour Cb et 2 Cr.
 * @param image un pointeur vers la structure image pour lire les informations liées à l'échantillonnage.
 */

void duplique_vertical_horizontal(Bloc ***MCU, uint8_t comp, JPGImage *const image);

#endif