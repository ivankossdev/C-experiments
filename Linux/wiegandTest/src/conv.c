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
int* hexToIntArray (char *data){

    int* outData = calloc(LEN_HEX_ARRAY, sizeof(int));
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

/* Преобразует 12 байтный массив в строку bin */
char* IntToBin(int *data, size_t lenArray){
    char* _data = calloc(LEN_BYTE * lenArray, sizeof(char));
    for(int i = 0, i_ = 0; i < lenArray; i++){           // Перебор массива int* data
        for(int i__ = LEN_BYTE - 1; i__ >= 0; i__--){         // Перебор целого числа побитово
            _data[i_] = (data[i] >> i__) & 0x01;
            i_++; 
        }
    }
    return _data;
}

void print12ByteString(char *data){
    for(int i = 0; i < LEN_HEX_ARRAY * LEN_BYTE; i++){
        printf("%d", data[i]);
        if(i % 8 == 7) printf(" ");
    }
    printf("\n\n");
}

void transformation(char *inputData){
    strcpy(rawString, inputData);
    int *intArray = hexToIntArray(rawString); 
    printf("Raw data wiegand %d\n%s\n",intArray[0], rawString);
    char *toBin = IntToBin(intArray, LEN_HEX_ARRAY);
    print12ByteString(toBin);
}

void getFacility(int *data){
    for(int i = 0; i < 4; i++){
        printf("[%d - 0x%x] ", i + ADDRES, data[i + ADDRES]);
    }
    printf("\n\n");
}