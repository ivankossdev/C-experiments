#ifndef DISPLAY_H
#define	DISPLAY_H

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include "shape.h"
#include "font.h"
#define X 9
#define Y 9

extern unsigned char dspl[X][Y];
void PrintString(char str[], bool slp);

#endif	/* DISPLAY_H */