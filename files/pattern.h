//Author: Donovan C
//Created 4/29/26
#ifndef PATTERN_H
#define PATTERN_H

typedef struct Coordinates Coordinates;
Coordinates* createCoord(int newX, int newY);
void delCoord(Coordinates *c);
void moveCoord(Coordinates *c, Coordinates *cNew); //Does not free original Coordinate
Coordinates* copyCoord(Coordinates *);
void setCoord(Coordinates *c, int newX, int newY);
int getXCoord(Coordinates *c);
int getYCoord(Coordinates *c);
typedef struct FormatPattern FormatPattern;
typedef struct OuterPattern OuterPattern; 
typedef struct CentralAlignmentPattern CentralAlignmentPattern;

#endif
