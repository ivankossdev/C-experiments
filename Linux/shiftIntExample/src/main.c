#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "handler.h"

int main(int argc, char* argv[]) {

    int digital = 0x8ff120fd; 
    unsigned char *intWord = toWordCharInt(digital);

    printf("0x%x\n", digital);

    for(int x = 0; x < (int)sizeof(int); x++ ){
        printCharBit(intWord[x]);
    }
    printf("\n");
    
    return 0;
}
