#ifndef SHAPE_H
#define	SHAPE_H

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

unsigned char ReverseChar(unsigned char ch);
unsigned char * Reverse(const unsigned char * array, int length);
unsigned char * Rotate(unsigned char * array_, int length);
unsigned char * LeftShiftArray(unsigned char * _array, int length);
unsigned char * GetLatlArray(char num);
unsigned char * GetCyrilicArray(int ch);

#endif	/* SHAPE_H */