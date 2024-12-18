#ifndef MEM_H
#define	MEM_H

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

void ShowData(unsigned char * array_, int length);
void DinMemArray(unsigned char * array_, int length);
unsigned char * ResultArray(unsigned char array_[], int length);
void ShowDataInArray(unsigned char * array_, int length);
int LeftShiftArray(unsigned char * array_, int length);
#endif	/* MEM_H */