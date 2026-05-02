//Author: Donovan C.
//Created: 4/29/26

const int BYTES_PER_PIXEL = 3; //specify 3 for rgb for simplicity
const int FILE_HEADER_SIZE = 14;
const int INFO_HEADER_SIZE = 40; //bitmaps have a total header size of 54 bytes

void genBmImage(unsigned char* image, int height, int width, char* imageFName) {
	int widthInBytes = width * BYTES_PER_PIXEL;
	unsigend char padding[3] = {0, 0, 0};
	int paddingSize = (4 - (widthInBytes) % 4) % 4;	
	int stride = (widthInBytes + paddingSize);

	FILE* imageFile = fopen(imageFName, "wb"); //wb for write treated as binary
	
	unsigned char* fileHeader = genBmFileHeader(height, stride);
	fwrite(fileHeader, 1, FILE_HEADER_SIZE, imageFile); //write object, num obj to write, size of obj, stream
	unsigned char* infoHeader = genBmInfoHeader(height, width);
	fwrite(infoHeader, 1, INFO_HEADER_SIZE, imageFile);

	for (int i = 0; i < height; i++) {
		fwrite(image + (i*widthInBytes), BYTES_PER_PIXEL, width, imageFile);
		fwrite(padding, 1, paddingSize, imageFile); //used to round out and shift to next correct pos
	}

	fclose(imageFile);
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
unsigned char* genBmInfoHeader(int height, int width) {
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
	infoHeader[ 4] = (unsigned char)(width);
	infoHeader[ 5] = (unsigned char)(width >> 8);
	infoHeader[ 6] = (unsigned char)(width >> 16);
	infoHeader[ 7] = (unsigned char)(width >> 24);
	infoHeader[ 8] = (unsigned char)(height);
	infoHeader[ 9] = (unsigned char)(height >> 8);
	infoHeader[10] = (unsigned char)(height >> 16);
	infoHeader[11] = (unsigned char)(height >> 24);
	infoHeader[12] = (unsigned char)(1);
	infoHeader[14] = (unsigned char)(BYTES_PER_PIXEL * 8);

	return infoHeader;
}

//FileHeader is goes: signature, File Size, Reserved (x2) and finally Offset to pixelArray
unsigned char* genBMFileHeader(int height, int stride) {
	int fSize = FILE_HEADER_SIZE + INFO_HEADER_SIZE + (stride * height);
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
	fileHeader[20] = (unsigned char)((height * width));
	fileHeader[21] = (unsigned char)((height * width) >> 8);
	fileHeader[22] = (unsigned char)((height * width) >> 16);
	fileHeader[23] = (unsigned char)((height * width) >> 24);
	return fileHeader;
}
