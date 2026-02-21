#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void decimalToBinary(int decimal, char *binary, int index) {
    if (index < 0) return;
    binary[index] = (decimal % 2) ? '1' : '0';
    decimalToBinary(decimal / 2, binary, index - 1);
}

void convertToBinary16Bit(int decimal, char *binaryStr) {
    for (int i = 0; i < 16; i++) {
        binaryStr[i] = '0';
    }
    binaryStr[16] = '\0';
    decimalToBinary(decimal, binaryStr, 15);
}

int main(int argc, char *argv[]) {
    int n = atoi(argv[1]);
    char *inputFile = argv[2];
    char *outputFile = argv[3];
    FILE *inFile = fopen(inputFile, "r");
    FILE *outFile = fopen(outputFile, "w");
    int decimal;
    char binaryStr[17];
    int count = 0;

    while (count < n && fscanf(inFile, "%d", &decimal) == 1) {
        convertToBinary16Bit(decimal, binaryStr);
        fprintf(outFile, "The binary equivalent of %d is %s\n", decimal, binaryStr);
        count++;
    }

    fclose(inFile);
    fclose(outFile);

    printf("PROGRAM EXECUTED");
    return 0;
}
