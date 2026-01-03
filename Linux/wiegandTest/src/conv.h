#ifndef _CONV_H_
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define LEN_HEX_ARRAY 12
#define LEN_BYTE 8 

int hexCharToInt(char c);
int* hexToIntArray (char* data); 
unsigned char* IntToBin(int* data);
extern char rawString[25];

#endif