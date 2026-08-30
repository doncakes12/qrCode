//Author: Donovan C.
//Created: 4/29/26
#include <stdlib.h>
#include "bitmapCreator.h"

const int BYTES_PER_PIXEL = 3; //specify 3 for rgb for simplicity
const int FILE_HEADER_SIZE = 14;
const int INFO_HEADER_SIZE = 40; //bitmaps have a total header size of 54 bytes

struct BitMap {
	int height;
	int width;
	char encodingType;
	unsigned int mode;
	unsigned int *pixelArr;
};

BitMap* genBitMap(int height, int width, char encodingType, unsigned int mode) {
	BitMap *bm = malloc(sizeof(BitMap));
	bm->height = height;
	bm->width = width;
	bm->encodingType = encodingType;
	bm->mode = mode;
	bm->pixelArr = malloc(height * width * sizeof(unsigned int));
	return bm;
}

void delBitMap(BitMap *bm) {
	if (bm->pixelArr != NULL) {
		free(bm->pixelArr);
		bm->pixelArr = NULL;
	}
	free(bm);
	return;
}


int getBmWidth(BitMap *bm) { return bm->width; }

int getBmHeight(BitMap *bm) { return bm->height; }

int getStride(BitMap *bm) {
	int widthInBytes = bm->width * BYTES_PER_PIXEL;
	int paddingSize = (4 - (widthInBytes % 4)) % 4;
	return (widthInBytes + paddingSize);
}

unsigned int* getBmPixelArr(BitMap *bm) {return bm->pixelArr; }

void setPixel(BitMap *bm, unsigned int pixelData, int xPos, int yPos) {
	if (xPos < 0 || yPos < 0) {
		printf("Invalid position Data");
		return;
	} else if (xPos >= bm->width || yPos >= bm->height) { //bm->width and bm->height are one larger than actual value
		printf("Invalid position Data");
		return;
	}
	bm->pixelArr[(xPos *  bm->width) + yPos] = 0xffffff & pixelData; //Color data is stored in lower 3 bytes
}
/* 
Info header is a bit longer
 InfoHeader Size, [0-3]
 imageWidth in pixels, [4-7]
 imageHeight in pixels, [8-11]
 num of color Planes, [12-13]
 bits per pixel, [14-15]
 compression, [16-19]
 imageSize, [20-23]
 pixelsPerMeterX (for printing/resolution) [24-27]
 pixelsPerMeterY (for printing/resolution) [28-31]
 num colors in color table/index [32-35]
 num of important colors (outdated/ generally not vital) [36-39]
*/
void printPixels(BitMap *bm) {
	for (int i = 0; i < bm->height; i++) {
		for (int j = 0; j < bm->width; j++) {
			printf("%x,",bm->pixelArr[i*bm->width+j]);
		}
		printf("\n");
	}
}

unsigned char* genBmInfoHeader(BitMap *bm) {
	static unsigned char infoHeader[] = {
		0,0,0,0,
		0,0,0,0,
		0,0,0,0,
		0,0,
		0,0,
		0,0,0,0,
		0,0,0,0,
		0,0,0,0,
		0,0,0,0,
		0,0,0,0,
		0,0,0,0
	};	
	infoHeader[ 0] = (unsigned char)(INFO_HEADER_SIZE);
	infoHeader[ 4] = (unsigned char)(bm->width);
	infoHeader[ 5] = (unsigned char)(bm->width >> 8);
	infoHeader[ 6] = (unsigned char)(bm->width >> 16);
	infoHeader[ 7] = (unsigned char)(bm->width >> 24);
	infoHeader[ 8] = (unsigned char)(bm->height);
	infoHeader[ 9] = (unsigned char)(bm->height >> 8);
	infoHeader[10] = (unsigned char)(bm->height >> 16);
	infoHeader[11] = (unsigned char)(bm->height >> 24);
	infoHeader[12] = (unsigned char)(1);
	infoHeader[14] = (unsigned char)(BYTES_PER_PIXEL * 8);
	infoHeader[20] = (unsigned char)((bm->height * bm->width));
	infoHeader[21] = (unsigned char)((bm->height * bm->width) >> 8);
	infoHeader[22] = (unsigned char)((bm->height * bm->width) >> 16);
	infoHeader[23] = (unsigned char)((bm->height * bm->width) >> 24);
	return infoHeader;
}

/*FileHeader struct:
signature:[0-1]
File Size:[2-5]
Reserved: [6-9]
Offset to pixelArray[10-13]
*/
unsigned char* genBmFileHeader(BitMap *bm, int stride) {
	int fSize = FILE_HEADER_SIZE + INFO_HEADER_SIZE + (stride * bm->height);
	static unsigned char fileHeader[] = {
		0, 0,
		0, 0, 0, 0,
		0, 0, 0, 0,
		0, 0, 0, 0
   	};

	fileHeader[ 0] = (unsigned char)('B');
	fileHeader[ 1] = (unsigned char)('M');
	fileHeader[ 2] = (unsigned char)(fSize);
	fileHeader[ 3] = (unsigned char)(fSize >> 8);
	fileHeader[ 4] = (unsigned char)(fSize >> 16);
	fileHeader[ 5] = (unsigned char)(fSize >> 24);
	fileHeader[10] = (unsigned char)(FILE_HEADER_SIZE + INFO_HEADER_SIZE);
	return fileHeader;
}

//generates bitmapImageFile
void genBmImageFile(BitMap *bm, char* imageFName) {
	int stride = getStride(bm);	
	int paddingSize = stride - (bm->width * BYTES_PER_PIXEL);
	unsigned int padding[] = {0};

//	printf("s:%i, pSize:%i\n", stride, paddingSize);

	FILE* imageFile = fopen(imageFName, "wb"); //wb for write treated as binary
	
	unsigned char* fileHeader = genBmFileHeader(bm, stride);
	fwrite(fileHeader, 1, FILE_HEADER_SIZE, imageFile); //write object, num obj to write, size of obj, stream
	unsigned char* infoHeader = genBmInfoHeader(bm);
	fwrite(infoHeader, 1, INFO_HEADER_SIZE, imageFile);

	//writes data from bitmap struct into here
	for (int i = 0; i < bm->height; i++) {
		for (int j = 0; j < bm->width; j++) {
			fwrite(bm->pixelArr + (i*bm->width + j), BYTES_PER_PIXEL, 1, imageFile);
		}
		if (paddingSize) {
			fwrite(padding, 1, paddingSize, imageFile);
		}
	}
	fclose(imageFile);
}
