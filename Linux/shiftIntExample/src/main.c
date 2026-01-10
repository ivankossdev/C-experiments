#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "handler.h"

int main(int argc, char* argv[]) {

    int digital = 231245; 
    unsigned char *intWord = toWordCharInt(digital);
    printf("DEC %d HEX 0x%X\n", digital, digital);
    printf("BIN 0b ");

    for(int x = 0; x < (int)sizeof(int); x++ ){
        printCharBit(intWord[x]);
    }
    printf("\n");
    printf("Count seg %d\n", countSegments(digital));
    unsigned int *intSegments = decToSegment(digital);

    for(int x = 0; x < countSegments(digital); x++ ){
        printf("[%d] %d \n", x, intSegments[x]);
    }
    printf("\n");
    
    return 0;
}
