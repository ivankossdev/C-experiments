#ifndef PRINT_H
#define	PRINT_H
#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include "shape.h"

#define SLEEP_ON true
#define SLEEP_OFF false

char * PrintBits(unsigned char * _array, int length);
void PrintString(char str[], bool slp);

#endif	/* PRINT_H */