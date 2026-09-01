//Author: Donovan C
//created: 4/28/26
#include "encoder.h"
#include <stdio.h>
#ifndef WHITE
#ifndef BLACK
#define WHITE 0xffffff
#define BLACK 0x000000
//Hella ineffecient could just write in conditionals in 1 loop but does not need to be super efficient bc there should only be three total in all qrCodes
void insertOuterPattern(OuterPattern *op, BitMap *bm) { //NOT CURRENTLY PAINTING SQUARE
	if (getBmHeight(bm) < getYCoord(getOuterRTCoordinates(op))) {
		printf("Outer Pattern too tall; Cannot be inserted into this bitMap");
		return;
	} else if (getBmWidth(bm) < getXCoord(getOuterRTCoordinates(op))) {
		printf("Outer Pattern too wide; Cannot be inserted into this bitMap");
		return;
	} else {//this is logic that uses ratio of 1:1:3:1:1
		//just gonna paint all black and then paint the white section
		for (int i = getXCoord(getOuterLBCoordinates(op)); i <= getXCoord(getOuterRTCoordinates(op)); i++) {
			for (int j = getYCoord(getOuterLBCoordinates(op)); j <= getYCoord(getOuterRTCoordinates(op)); j++) {
				if (getOuterPatternInvert(op)) {
					setPixel(bm, WHITE, i, j);
				} else {
					setPixel(bm, BLACK, i, j);
				}
			}
		}
		for (int i = 1 + getXCoord(getOuterLBCoordinates(op)); i <= getXCoord(getOuterRTCoordinates(op)) - 1; i++) {
			for (int j = 1 + getYCoord(getOuterLBCoordinates(op)); j <= getYCoord(getOuterRTCoordinates(op)) - 1; j++) {
				//This will be inverted from previous
				if (getOuterPatternInvert(op)) {
					setPixel(bm, BLACK, i, j);
				} else {
					setPixel(bm, WHITE, i, j);
				}	
			}
		}
		for (int i = 2 + getXCoord(getOuterLBCoordinates(op)); i <= getXCoord(getOuterRTCoordinates(op)) - 2; i++) {
			for (int j = 2 + getYCoord(getOuterLBCoordinates(op)); j <= getYCoord(getOuterRTCoordinates(op)) - 2; j++) {
				if (getOuterPatternInvert(op)) {
					setPixel(bm, WHITE, i, j);
				} else {
					setPixel(bm, BLACK, i, j);
				}
			}
		}
	}
	return;
}

void insertCentralPattern(CentralAlignmentPattern *cap, BitMap *bm) {
	int xCenter = getXCoord(getCentralAlignmentCoordinates(cap));
	int yCenter = getYCoord(getCentralAlignmentCoordinates(cap));
	for (int i = xCenter - 2; i <= xCenter + 2; i++) {
		for (int j = yCenter - 2; j <= yCenter + 2; j++) {
			if (getCentralPatternInvert(cap)) {
				setPixel(bm, WHITE, i, j);
			} else {
				setPixel(bm, BLACK, i, j);
			}
		}
	}
	for (int i = xCenter - 1; i <= xCenter + 1; i++) {
		for (int j = yCenter - 1; j <= yCenter + 1; j++) {
			if (getCentralPatternInvert(cap)) {
				setPixel(bm, BLACK, i, j);
			} else {
				setPixel(bm, WHITE, i, j);
			}
		}
	}
	(getCentralPatternInvert(cap)) ? setPixel(bm, WHITE, xCenter, yCenter) : setPixel(bm, BLACK, xCenter, yCenter);
}


#endif
#endif
