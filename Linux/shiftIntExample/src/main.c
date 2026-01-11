#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "handler.h"

void leftShift(unsigned int *segments, int cnt){
    for(int x = 0; x < cnt; x++ ){
        if(x < cnt - 1){
            segments[x] = segments[x + 1]; 
        }
        else{
            segments[x] = 0;
        }
        printf("[%d] %d \n", x, segments[x]);
    }
    printf("\n");
}

int main(int argc, char* argv[]) {

    int digital = 123456; 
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
        leftShift(intSegments, countSegments(digital)); 
        // printf("[%d] %d \n", x, intSegments[x]);
    }
    printf("\n");
    
    return 0;
}
