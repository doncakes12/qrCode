//Author: Donovan C.
//Created: 4/29/26
#ifndef BITMAPCREAOR_H
#define BITMAPCREATOR_H
#include <stdio.h>

typedef struct BitMap BitMap;

BitMap* genBitMap(int height, int width);
void delBitMap(BitMap *bm);

void genBmImageFile(BitMap *bm, char* imageFName);
unsigned char* genBmInfoHeader(BitMap *bm);
unsigned char* genBmFileHeader(BitMap *bm, int stride);

#endif
