#ifndef SHAPE_H
#define	SHAPE_H

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

void Reverse(unsigned char * array, int countElemnts);
unsigned char * Rotate(unsigned char * array_, int length);
unsigned char * Copy(unsigned char * array_, int length);
char * PrintBits(unsigned char * data, int length);
int LeftShiftArray(unsigned char * array_, int length);

#endif	/* SHAPE_H */