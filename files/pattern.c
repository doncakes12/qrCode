//Author: Donovan C
//Created: 5/1/26
#include <stdlib.h>
#include "pattern.h"

struct Coordinates {
	int x;
	int y;
};

//Stores 15 bits, 2 bits for Error correction 3 bits for mask pattern
struct FormatPattern {};

//Ratio is 1:1:3:1:1
//Difference of 1 should be found except at corners with difference of 2 (for space)
struct OuterPattern {};
//located symmetrically about diagonal with placement as follows
//versionNum{1, [2,6], [7-13], [14-20], [21-27], [28-34], [35-40]}: numOfPatterns{0, 1, 6, 13, 22, 33, 46} 
struct CentralAlignmentPattern {};

Coordinates* createCoord(int newX, int newY) {
	Coordinates *c = malloc(sizeof(Coordinates));
	c->x = newX;
	c->y = newY;
	return c;
}
void delCoord(Coordinates *c) { free(c); return; };
void moveCoord(Coordinates *c, Coordinates *cNew) {
	c->x = cNew->y;
	c->y = cNew->y;
}
Coordinates* copyCoord(Coordinates *c) {
	Coordinates *cNew = createCoord(c->x, c->y);
	return cNew;
}
void setCoord(Coordinates *c, int newX, int newY) { c->x = newX; c->y = newY; };
int getXCoord(Coordinates *c) { return c->x; };
int getYCoord(Coordinates *c) { return c->y; };

