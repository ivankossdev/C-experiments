#ifndef _HANDLER_H_
#include <stdio.h>
#include <stdlib.h>

#define LEN_BYTE 8
char getIntByte(int dig, int shift);
char *toWordCharInt(int dig);
void printBitCharArray(char *data, int arrayPos);

#endif /* _HANDLER_H_ */