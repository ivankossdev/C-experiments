#ifndef SHAPE_H
#define	SHAPE_H

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

unsigned char * Reverse(unsigned char * array, int length);
unsigned char * Rotate(unsigned char * array_, int length);
unsigned char * Copy(unsigned char * array_, int length);
unsigned char * LeftShiftArray(unsigned char * _array, int length);
char * PrintBits(unsigned char * data, int length);
unsigned char * GetSimvolArray(char num);

#endif	/* SHAPE_H */