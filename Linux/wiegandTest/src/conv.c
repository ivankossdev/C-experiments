#include "conv.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
int *hexToIntArray(char *data) {

    int *outData = calloc(LEN_HEX_ARRAY, sizeof(int));
    int arrayCount = 0;
    for (int i = 0; i < (int)strlen(data); i++) {
        if (!(i % 2))
            outData[arrayCount] = hexCharToInt(rawString[i]) << 4;
        else {
            outData[arrayCount] |= hexCharToInt(rawString[i]);
            arrayCount++;
        }
    }
    return outData;
}

/* Преобразует 12 байтный массив в строку bin */
char *IntToBin(int *data) {
    char *_data = calloc(LEN_BYTE * LEN_HEX_ARRAY, sizeof(char));
    for (int i = 0, i_ = 0; i < LEN_HEX_ARRAY; i++) {         // Перебор массива int* data
        for (int i__ = LEN_BYTE - 1; i__ >= 0; i__--) {       // Перебор целого числа побитово
            _data[i_] = (data[i] >> i__) & 0x01;
            i_++;
        }
    }
    return _data;
}

/* Печатает 12 байтную строку побитово с разделением по 8 бит */
void print12ByteString(char *data) {
    for (int i = 0; i < LEN_HEX_ARRAY * LEN_BYTE; i++) {
        printf("%d", data[i]);
        if (i % 8 == 7) printf(" ");
    }
    printf("\n");
}

/* Функция выводит в консоль данные номера карты и фасилити код */
void transformation(char *inputData) {
    strcpy(rawString, inputData);
    int *intArray = hexToIntArray(rawString);
    printf("Raw data wiegand %d\n%s\n", intArray[0], rawString);
    char *toBin = IntToBin(intArray);
    print12ByteString(toBin);
    int fCode = getCardData(intArray, FACILITY_CODE);
    int cNum = getCardData(intArray, CARD_NUMBER);
    printf("FACILITY_CODE DEC %d, HEX 0x%x\n", fCode, fCode);
    printf("CARD_NUMBER   DEC %d, HEX 0x%x\n", cNum, cNum);
    printf("\n");
}

/* Получает фасилити код или номер карты */
int getCardData(int *data, CardData card) {

    int internalData = 0;
    int fCodeCnt = 7;
    int crdCnt = 15;

    for (int i = 0, bitPosition = 0; i < END_BYTES; i++) {              // Перебор массива int* data
        for (int i__ = LEN_BYTE - 1; i__ >= 0; i__--) {                 // Перебор целого числа побитово
            if (bitPosition >= 7 && bitPosition < 31) {
                switch (card) {
                    case FACILITY_CODE:
                        if (bitPosition <= 14) {
                            internalData |= ((data[i + ADDRES] >> i__) & 0x01) << fCodeCnt;
                            fCodeCnt--;
                        }
                        break;
                    case CARD_NUMBER:
                        if (bitPosition > 14) {
                            internalData |= ((data[i + ADDRES] >> i__) & 0x01) << crdCnt;
                            crdCnt--;
                        }
                        break;
                    default: internalData = -1;
                }
            }
            bitPosition++;
        }
    }

    return internalData;
}