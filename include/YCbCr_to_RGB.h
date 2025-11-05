#ifndef _RGB_H_
#define _RGB_H_

#include "common.h"
/**
 * @brief effectue la transformation YCbCr vers RGB.
 * prend une instance de la structure image dont les attributs ColorYBlocs ,ColorCbBlocs, ColorCrBlocs 
 * contiennent les valeurs YCbCr et remplie les attributs ColorRBlocs, ColorGBlocs, ColorBBlocs 
 * 
 * @param image un pointeur vers l'image sur laquelle on fera la transformation YCbCr vers RGB.
 */
extern int YCbCrToRGB(JPGImage *const image);

#endif