#include "handler.h"

int getIntByte(int *dig, int shift){
    return (*dig >> 8 * shift ) & 0xff; 
}

char *toWordCharInt(int dig){
    char *result = calloc(4, sizeof(char));
    for(int x = (int)sizeof(int) - 1, i = 0; x >= 0; x--, i++){
        result[i] = (char)((dig >> 8 * x ) & 0xff);
    }
    return result;
}

void printBitChar(char data){
    for(int i = LEN_BYTE - 1; i >= 0; i--){         
        printf("%d", (data >> i) & 0x01);
    }
    printf(" ");  
}