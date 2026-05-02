//Author: Donovan C
//Created: 5/1/26
#include <stdlib.h>
#include "pattern.h"

struct Coordinates {
	int x;
	int y;
};

struct Pattern {};
struct OuterPattern {};
struct CentralAlignmentPattern {};

Coordinates* createCoord(int newX, int newY) {
	Coordinates *c = malloc(sizeof(Coordinates));
	c->x = newX;
	c->y = newY;
	return c;
}
void delCoord(Coordinates *c) { free(c); return; };
void setCoord(Coordinates *c, int newX, int newY) { c->x = newX; c->y = newY; };
int getXCoord(Coordinates *c) { return c->x; };
int getYCoord(Coordinates *c) { return c->y; };

