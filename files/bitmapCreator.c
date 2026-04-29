//Author: Donovan C.
//Created: 4/29/26

const int BYTES_PER_PIXEL = 3; //specify 3 for rgb for simplicity
const int FILE_HEADER_SIZE = 14;
const int INFO_HEADER_SIZE = 40; //bitmaps have a total header size of 54 bytes

void genBmImage(unsigned char* image, int height, int width, char* imageFName) {
	int widthInBytes = width * BYTES_PER_PIXEL;

	unsigend char padding[3] = {0, 0, 0};
	int paddingSize = (4 - (widthInBytes) % 4) % 4;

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

unsigned char* genBmInfoHeader(int height, int width) {
}

unsigned char* genBMFileHeader(int height, int stride) {

}
