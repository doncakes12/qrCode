//Author: Donovan C
//Created: 5/1/26
#include <stdlib.h>
#include "pattern.h"
//NOTE: Canvas space (0,0) bottom left
struct Coordinates {
	int x;
	int y;
};

//Stores 15 bits, 2 bits for Error correction 3 bits for mask pattern
struct FormatPattern {};

//Ratio is 1:1:3:1:1
//Difference of 1 should be found except at corners with difference of 2 (for space)
struct OuterPattern {
	bool invert; //if false -> inside 3x3 is black
	Coordinates *lbCorner;
	Coordinates *rtCorner;
};
//MAY WANT TO GO BACK AND CHANGE (i.e. only 1 pointer (since size is standard), note must declare CoordPointers outside of createOuterPattern or else will memLeak/double free
OuterPattern* createOuterPattern(bool newInvert, Coordinates *newlbCorner, Coordinates *newrtCorner) {
	OuterPattern *op = malloc(sizeof(OuterPattern));
	op->invert = newInvert;
	op->lbCorner = newlbCorner; 
	op->rtCorner = newrtCorner;
}

void delOuterPattern(OuterPattern *op) { //Be weary of double frees
	if (op->lbCorner != NULL)
		delCoord(op->lbCorner);
	if (op->rtCorner != NULL)
		delCoord(op->rtCorner);
	free(op); 
	op = NULL;
	return;
}

void moveOuterPattern(OuterPattern *op, OuterPattern *newOp) {
	newOp->invert = op->invert;
	newOp->lbCorner = op->lbCorner;
	newOp->rtCorner = op->rtCorner;
}

OuterPattern* copyOuterPattern(OuterPattern *op) {//need to copy coordinates first or will cause problems
	OuterPattern *newOp = createOuterPattern(op->invert, op->lbCorner, op->rtCorner);
	return newOp;
}

void setLBCoordinates(OuterPattern *op, Coordinates *newCoords) { op->lbCorner = newCoords; }
void setRTCoordinates(OuterPattern *op, Coordinates *newCoords) { op->rtCorner = newCoords; }
Coordinates* getLBCoordinates(OuterPattern *op) { return op->lbCorner; }
Coordinates* getRTCoordinates(OuterPattern *op) { return op->rtCorner; }
void setOuterPatternInvert(OuterPattern *op, bool newInvert) { op->invert = newInvert; }
bool getOuterPatternInvert(OuterPattern *op) { return op->invert; }
//located symmetrically about diagonal with placement as follows
//versionNum{1, [2,6], [7-13], [14-20], [21-27], [28-34], [35-40]}: numOfPatterns{0, 1, 6, 13, 22, 33, 46} 
struct CentralAlignmentPattern {};

Coordinates* createCoord(int newX, int newY) {
	Coordinates *c = malloc(sizeof(Coordinates));
	c->x = newX;
	c->y = newY;
	return c;
}
void delCoord(Coordinates *c) {
	if (c != NULL) {
		free(c);
		c=NULL;
	}
	return;
};
void moveCoord(Coordinates *c, Coordinates *cNew) {
	c->x = cNew->x;
	c->y = cNew->y;
}
Coordinates* copyCoord(Coordinates *c) {
	Coordinates *cNew = createCoord(c->x, c->y);
	return cNew;
}
void setCoord(Coordinates *c, int newX, int newY) { c->x = newX; c->y = newY; };
int getXCoord(Coordinates *c) { return c->x; };
int getYCoord(Coordinates *c) { return c->y; };

