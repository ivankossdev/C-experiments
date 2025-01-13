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
#define STOP true
#define NOT_STOP false
#define DOT_ON true
#define DOT_OFF false
#define LOOP_ON true
#define LOOP_OFF false

typedef struct{
    int x;
    int y;
} TCrd;

extern unsigned char displayNew[SIZE];
void PrintString(char str[], bool slp);
char * CreateString(unsigned char myInt);
void ShowDisplayNew(unsigned char * dsp);
char * PrintBits(unsigned char * _array, int length);
void InsertDotToDisplay(TCrd * crd, bool dotOn);
void InsertShapeToDisplay(TCrd * crd, unsigned char * arr, int cArr, bool insert);
void ShowDisplayAndClear(TCrd * crd_, unsigned char * shape, int cntShape);
void InsertStringToDisplay(TCrd * crd_ ,char * str);
int ShiftOneBit(bool stop,  bool loop);
void ShiftLongString(char * longStr);
void ClearDisplay(void);

#endif	/* DISPLAY_H */