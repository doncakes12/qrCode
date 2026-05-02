//Author: Donovan C
//Created 4/29/26
#ifndef PATTERN_H
#define PATTERN_H

typedef struct Coordinates Coordinates;
Coordinates* createCoord(int, int);
void delCoord(Coordinates *);
void setCoord(Coordinates *, int, int);
int getXCoord(Coordinates *);
int getYCoord(Coordinates *);
typedef struct Pattern Pattern;
typedef struct OuterPattern OuterPattern; //Ratio is 1: 1: 3: 1: 1
typedef struct CentralAlignmentPattern CentralAlignmentPattern;

#endif
