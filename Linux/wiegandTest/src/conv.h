#ifndef _CONV_H_
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int hexCharToInt(char c);
int* hexToIntArray (char* data); 
void IntToBin(int* data);
extern char rawString[25];

#endif