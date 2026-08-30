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

void setOuterLBCoordinates(OuterPattern *op, Coordinates *newCoords) { 
	delCoord(op->lbCorner);
	op->lbCorner = newCoords; 
}
void setOuterRTCoordinates(OuterPattern *op, Coordinates *newCoords) { 
	delCoord(op->rtCorner);
	op->rtCorner = newCoords;
}
Coordinates* getOuterLBCoordinates(OuterPattern *op) { return op->lbCorner; }
Coordinates* getOuterRTCoordinates(OuterPattern *op) { return op->rtCorner; }
void setOuterPatternInvert(OuterPattern *op, bool newInvert) { op->invert = newInvert; }
bool getOuterPatternInvert(OuterPattern *op) { return op->invert; }
//located symmetrically about diagonal with placement as follows
//versionNum{1, [2,6], [7-13], [14-20], [21-27], [28-34], [35-40]}: numOfPatterns{0, 1, 6, 13, 22, 33, 46} 
struct CentralAlignmentPattern {
	bool invert;
	Coordinates *lbCorner;
	Coordinates *rtCorner;
};

CentralAlignmentPattern* createCentralAlignmentPattern(bool newInvert, Coordinates *newlbCorner, Coordinates *newrtCorner) {
	CentralAlignmentPattern *cap = malloc(sizeof(CentralAlignmentPattern));
	cap->invert = newInvert;
	cap->lbCorner = newlbCorner;
	cap->rtCorner = newrtCorner;
	return cap;
}

void delCentralAlignmentPattern(CentralAlignmentPattern *cap) {
	if (cap->lbCorner != NULL)
		delCoord(cap->lbCorner);
	if (cap->rtCorner != NULL)
		delCoord(cap->rtCorner);
	free(cap);
	cap = NULL;
	return;
}

void moveCentraAlignmentPattern(CentralAlignmentPattern *cap, CentralAlignmentPattern *newCap) {
	newCap->invert = cap->invert;
	newCap->lbCorner = cap->lbCorner;
	newCap->rtCorner = cap->rtCorner;
}

CentralAlignmentPattern* copyCentralAlignmentPattern(CentralAlignmentPattern *cap) {
	CentralAlignmentPattern *newCap = createCentralAlignmentPattern(cap->invert, cap->lbCorner, cap->rtCorner);
	return newCap;
}

void setCentralLBCoordinates(CentralAlignmentPattern *cap, Coordinates *newCoords) { 
	delCoord(cap->lbCorner);	
	cap->lbCorner = newCoords;
}

void setCentralRTCoordinates(CentralAlignmentPattern *cap, Coordinates *newCoords) {
	delCoord(cap->rtCorner);
	cap->rtCorner = newCoords;
}

Coordinates* getCentralLBCoordinates(CentralAlignmentPattern *cap) { return cap->lbCorner; }
Coordinates* getCentralRTCoordinates(CentralAlignmentPattern *cap) { return cap->rtCorner; }

void setCentralPatternInvert(CentralAlignmentPattern *cap, bool newInvert) { cap->invert = newInvert; }
bool getCentralPatternInvert(CentralAlignmentPattern *cap) { return cap->invert; }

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

