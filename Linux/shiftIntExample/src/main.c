#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "handler.h"

int main(int argc, char* argv[]) {

    int digital = 0x8ff100ff; 
    printf("%x \n", getIntByte(&digital, 0));
    char *intWord = toWordCharInt(digital);

    printf("0x%x\n", digital);

    for(int x = 0; x < (int)sizeof(int); x++ ){
        printBitChar(intWord[x]);
    }
    printf("\n");
    
    return 0;
}
