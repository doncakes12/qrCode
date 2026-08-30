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
void setOuterLBCoordinates(OuterPattern *op, Coordinates *newCoords);
void setOuterRTCoordinates(OuterPattern *op, Coordinates *newCoords);
Coordinates* getOuterLBCoordinates(OuterPattern *op);
Coordinates* getOuterRTCoordinates(OuterPattern *op);
void setOuterPatternInvert(OuterPattern *op, bool newInvert);
bool getOuterPatternInvert(OuterPattern *op);

typedef struct CentralAlignmentPattern CentralAlignmentPattern;
CentralAlignmentPattern* createCentralAlignmentPattern(bool newInvert, Coordinates *newlbCorner, Coordinates *newrtCorner);
void delCentralAlignmentPattern(CentralAlignmentPattern *cap);
void moveCentralAlignmentPattern(CentralAlignmentPattern *cap, CentralAlignmentPattern *newCap); //Same as before (Does not free orig)
CentralAlignmentPattern* copyCentralAlignmentPattern(CentralAlignmentPattern *cap); //Not deep copy (pointers share data)
void setCentralLBCoordinates(CentralAlignmentPattern *cap, Coordinates *newCoords);
void setCentralRTCoordinates(CentralAlignmentPattern *cap, Coordinates *newCoords);
Coordinates* getCentralLBCoordinates(CentralAlignmentPattern *cap);
Coordinates* getCentralRTCoordinates(CentralAlignmentPattern *cap);
void setCentralPatternInvert(CentralAlignmentPattern *cap, bool newInvert);
bool getCentralPatternInvert(CentralAlignmentPattern *cap);
#endif
