#ifndef DISPLAY_H
#define	DISPLAY_H

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include "shape.h"
#include "font.h"
#define COLUMN 4
#define SIZE 32

extern unsigned char displayNew[SIZE];
void PrintString(char str[], bool slp);
char * CreateString(unsigned char myInt);
void PrintDisplayNew(unsigned char * dsp);
int LeftShiftArray(unsigned char * array_, int length);

#endif	/* DISPLAY_H */