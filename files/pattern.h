//Author: Donovan C
//Created 4/29/26
#ifndef PATTERN_H
#define PATTERN_H

typedef struct Coordinates Coordinates;
Coordinates* createCoord(int newX, int newY);
void delCoord(Coordinates *c);
void moveCoord(Coordinates *c, Coordinates *cNew); //Does not free original Coordinate
Coordinates* copyCoord(Coordinates *); //deep copy (i.e. creates new pointers)
void setCoord(Coordinates *c, int newX, int newY);
int getXCoord(Coordinates *c);
int getYCoord(Coordinates *c);

typedef struct FormatPattern FormatPattern;

typedef struct OuterPattern OuterPattern;
OuterPattern* createOuterPattern(bool newInvert, Coordinates *newlbCorner, Coordinates *newrtCorner);
void delOuterPattern(OuterPattern *op);
void moveOuterPattern(OuterPattern *op, OuterPattern *newOp); //Same as before (does not free orig)
OuterPattern* copyOuterPattern(OuterPattern *op); //Not deep copy bc pointers
//Might be able to combine / flatten by just using one method with an extra param for which one to switch
void setLBCoordinates(OuterPattern *op, Coordinates *newCoords);
void setRTCoordinates(OuterPattern *op, Coordinates *newCoords);
Coordinates* getLBCoordinates(OuterPattern *op);
Coordinates* getRTCoordinates(OuterPattern *op);
void setOuterPatternInvert(OuterPattern *op, bool newInvert);
bool getOuterPatternInvert(OuterPattern *op);
typedef struct CentralAlignmentPattern CentralAlignmentPattern;

#endif
