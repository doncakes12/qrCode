//Author: Donovan C
//Created 4/28/26
#include <stdio.h>
#include <stdlib.h>
#include "encoder.h"
#define MAX_DATA_SIZE 1024

void help() {
	printf("Encoder [version] [error_correction] [data]\n");
	printf("version<N,A,B,K>: N=numeric, A=alphaNumeric, B=Binary, K=Kanji\n");
	printf("error_correction<L,M,Q,H>: L=7%, M=14%, Q=25%, H=30%\n");
	printf("data[1024]: data to encode; Maximum of 1024 chars\n");
}

static char err_Correction;
static char* data;
static char version;

void checkValidVersion(char v) {
	if (v == 'N' || v == 'A' || v == 'B' || v == 'K')
		return;
	printf("Invalid version value:%c\n", v);
	exit(1);
}

void checkValidErrCorr(char errCorr) {
	if (errCorr == 'L' || errCorr == 'M' || errCorr == 'Q' || errCorr == 'H')
			return;
	printf("Invalid error correction value:%c\n", errCorr);
	exit(1);
}

void checkValidData(char* d) {
	char c = '\0';
	int iter = 0;
	while (d[iter] != '\0') {
		iter++;
		if (iter > MAX_DATA_SIZE) {
			printf("DATA too long\n");
			exit(1);
		}
	}
}

int main (int argc, char **argv) {
	switch (argc) {
		case 4:
			checkValidVersion(*argv[1]);
			version = *argv[1];
			checkValidErrCorr(*argv[2]);
			err_Correction = *argv[2];
			checkValidData(argv[3]);
			data = argv[3];
			printf("%i, %c, %s\n", version, err_Correction, data);
			break;
		default:
			help();
			break;
	}	
	return 0;
}
