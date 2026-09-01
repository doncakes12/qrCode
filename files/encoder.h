//Author: Donovan C
//created 4/28/26
#ifndef ENCODER_H
#define ENCODER_H
#include "./bitmapCreator.h"
#include "./pattern.h"

void insertOuterPattern(OuterPattern *op, BitMap *bm);
void insertCentralPattern(CentralAlignmentPattern *cap, BitMap *bm);
#endif
