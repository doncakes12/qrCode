//Author: Donovan C
//created: 4/28/26
#include "encoder.h"
#include <stdio.h>
void insertOuterPattern(OuterPattern *op, BitMap *bm) { //NOT CURRENTLY PAINTING SQUARE
	if (getBmHeight(bm) < getYCoord(getRTCoordinates(op))) {
		printf("Outer Pattern too tall; Cannot be inserted into this bitMap");
		return;
	} else if (getBmWidth(bm) < getXCoord(getRTCoordinates(op))) {
		printf("Outer Pattern too wide; Cannot be inserted into this bitMap");
		return;
	} else {//this is logic that uses ratio of 1:1:3:1:1
		//just gonna paint all black and then paint the white section
		for (int i = getXCoord(getLBCoordinates(op)); i < getXCoord(getRTCoordinates(op)); i++) {
			for (int j = getYCoord(getLBCoordinates(op)); j < getYCoord(getRTCoordinates(op)); j++) {
				if (getOuterPatternInvert(op)) {
					setPixel(bm, 0xff0000, i, j);
				} else {
					setPixel(bm, 0xffffff, i, j);
				}
				printf("Painted (%i, %i)\n", i, j);
			}
		}
	}
	return;
}

