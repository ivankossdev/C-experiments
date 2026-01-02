#include "conv.h"

char rawString[25] = {'\0'};

/* Преобразует символ char в int */
int hexCharToInt(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
   
    return -1; 
}

/* Преобразует строку в массив int 24 байта в 12 байт int */
int* hexToIntArray (char* data){

    int* outData = calloc(12, sizeof(int));
    int arrayCount = 0;
    for(int i = 0; i < (int)strlen(data); i++){
        if(!(i % 2))
            outData[arrayCount] = hexCharToInt(rawString[i]) << 4;
        else {
            outData[arrayCount] |= hexCharToInt(rawString[i]);
            arrayCount++;
        }
    }
    return outData; 
}

void IntToBin(int* data){
    for(int i = 0; i < 12; i++){           // Перебор массива int* data
        for(int i__ = 7; i__ >= 0; i__--){ // 
            printf("%d", (data[i] >> i__) & 0x01);
        }
        printf(" ");
    }
    printf("\n");
}