#ifndef _CONV_H_
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define LEN_HEX_ARRAY 12
#define LEN_BYTE 8 
#define ADDRES 8
#define END_BYTES 4

// 1A0000000000000002363647 -> 1B1B23                                         1 - не четное к-во бит| четное к-во бит 1               
// 00011010 00000000 00000000 00000000 00000000 00000000 00000000 00000000  000000 1 | 00011011  0001 | 1011 00100011 | 1
// 00011010 00000000 00000000 00000000 00000000 00000000 00000000 00000000  000000 1 | 00011011  0001101100100011 | 1

// 1A00000000000000005295B2 -> 294AD9                                         0 - четное к-во бит   | не четное к-во бит 0
// 00011010 00000000 00000000 00000000 00000000 00000000 00000000 00000000  000000 0 | 00101001  0100 | 1010 11011001 | 0
// 00011010 00000000 00000000 00000000 00000000 00000000 00000000 00000000  000000 0 | 00101001  0100101011011001 | 0

typedef enum {
    FACILITY_CODE, 
    CARD_NUMBER
} CardData;

int hexCharToInt(char c);
int *hexToIntArray (char *data); 
char *IntToBin(int *data);
void print12ByteString(char *data);
void transformation(char *inputData);
int getCardData(int *data, CardData card);
extern char rawString[25];

#endif