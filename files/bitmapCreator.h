//Author: Donovan C.
//Created: 4/29/26
#ifndef BITMAPCREAOR_H
#define BITMAPCREATOR_H
#include <stdio.h>

extern const int BYTES_PER_PIXEL;
extern const int FILE_HEADER_SIZE;
extern const int INFO_HEADER_SIZE;

typedef struct BitMap BitMap;

BitMap* genBitMap(int height, int width, char encodingType, unsigned int mode);
void delBitMap(BitMap *bm);

int getBmWidth(BitMap *bm);
int getBmHeight(BitMap *bm);
int getStride(BitMap *bm);
unsigned int* getBmPixelArr(BitMap *bm);
void setPixel(BitMap *bm, unsigned int pixelData, int xPos, int yPos);
void printPixels(BitMap *bm);
void genBmImageFile(BitMap *bm, char* imageFName);
unsigned char* genBmInfoHeader(BitMap *bm);
unsigned char* genBmFileHeader(BitMap *bm, int stride);

#endif
