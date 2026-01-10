#include "handler.h"

int getIntByte(int *dig, int shift){
    return (*dig >> 8 * shift) & 0xff; 
}

unsigned char *toWordCharInt(int dig){
    unsigned char *result = calloc(4, sizeof(unsigned char));
    for(int x = (int)sizeof(int) - 1, i = 0; x >= 0; x--, i++){
        result[i] = (unsigned char)getIntByte(&dig, x);
    }
    return result;
}

void printCharBit(char data){
    for(int i = LEN_BYTE - 1; i >= 0; i--){         
        printf("%d", (data >> i) & 0x01);
    }
    printf(" ");  
}