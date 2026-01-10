#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "handler.h"

int main(int argc, char* argv[]) {

    int digital = 0x8ff120fd; 
    int *intWord = toWordCharInt(digital);

    printf("0x%x\n\n", digital);

    for(int x = 0; x < (int)sizeof(int); x++ ){
        printBits(intWord[x]);
        printf("0x%x\n", (unsigned char)intWord[x]); 
    }
    printf("\n");
    
    return 0;
}
