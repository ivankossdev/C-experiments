#ifndef _CONV_H_
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define LEN_HEX_ARRAY 12
#define LEN_BYTE 8 
#define ADDRES 8

// 1A0000000000000002363647 -> D71B1B23                                         1 - не четное к-во бит| четное к-во бит 1               
// 00011010 00000000 00000000 00000000 00000000 00000000 00000000 00000000  000000 1 | 00011011  0001 | 1011 00100011 | 1
// 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 1101011 1   00011011  0001 | 1011 00100011 |

// 1A00000000000000005295B2 -> 8B294AD9                                         0 - четное к-во бит   | не четное к-во бит 0
// 00011010 00000000 00000000 00000000 00000000 00000000 00000000 00000000  000000 0 | 00101001  0100 | 1010 11011001 | 0 
// 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 1000101 1 | 00101001  0100 | 1010 11011001 |

int hexCharToInt(char c);
int *hexToIntArray (char *data); 
char *IntToBin(int *data, size_t lenArray);
void print12ByteString(char *data);
void transformation(char *inputData);
void getFacility(int *data);
extern char rawString[25];

#endif