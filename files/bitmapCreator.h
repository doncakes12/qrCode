//Author: Donovan C.
//Created: 4/29/26
#ifndef BITMAPCREAOR_H
#define BITMAPCREATOR_H
#include <stdio.h>

unsigned char* genBmInfoHeader(int height, int width);
unsigned char* genBmFileHeader(int heignt, int stride);
void genBmImage(unsigned char* image, int height, int width, char* imageFName);
#endif
