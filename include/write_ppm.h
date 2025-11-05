#ifndef _PPM_H_
#define _PPM_H_

#include "common.h"

/**
 * @brief Fonction transformant "jpeg ou jpg" dans le nom du fichier par
 * "ppm" ou "pgm" selon si l'image est en noir et blanc ou non.
 *
 * @param filename pointeur pointant vers le nom du fichier .
 * @return retourne le nom du fichier mais avec ".ppm" à la fin.
 */

extern char *replaceFileExtensiontoPPMorPGM(char *filename, bool Black_and_White);
/**
 * @brief Fonction écrivant le fichier ppm ou pgm (pour grayscale) .
 *
 * @param image pointeur pointant vers une instance JPGImage contenant les informations
 * nécessaires pour l'écriture du fichier .
 */
extern int write_ppm_to_file(JPGImage *const image);

#endif