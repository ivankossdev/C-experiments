#ifndef _HANDLER_H_
#include <stdio.h>
#include <stdlib.h>

#define LEN_BYTE 8

int getIntByte(int *dig, int shift);
unsigned char *toWordCharInt(int dig);
void printCharBit(char data);
int countSegments(int digital);
unsigned int *decToSegment(int digital);

#endif /* _HANDLER_H_ */