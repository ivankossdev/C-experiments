#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "handler.h"

int main(int argc, char* argv[]) {

    int digital = 1234567890; 
    decToSegment(digital);
    printf("\n");

    unsigned char *intWord = toWordCharInt(digital);

    printf("HEX 0x%X DEC %d\n", digital, digital);

    printf("BIN 0b");
    for(int x = 0; x < (int)sizeof(int); x++ ){
        printCharBit(intWord[x]);
    }
    printf("\n");
    
    return 0;
}
