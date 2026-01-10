#include "handler.h"

char getIntByte(int dig, int shift){
    return (dig >> 8 * shift ) & 0xff; 
}

char *toWordCharInt(int dig){
    char *result = calloc(4, sizeof(int));
    for(int x = (int)sizeof(int) - 1, i = 0; x >= 0; x--, i++){
        result[i] = getIntByte(dig, x);
    }
    return result;
}

void printBitCharArray(char *data, int arrayPos){
    for(int i = LEN_BYTE - 1; i >= 0; i--){         
        printf("%d", (data[arrayPos]>> i) & 0x01);
    }
    printf(" ");
}