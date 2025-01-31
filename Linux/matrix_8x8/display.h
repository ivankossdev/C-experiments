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
char * CreateString(unsigned char myInt);
void ShowDisplayNew(void);
void InsertDotToDisplay(TCrd * crd, bool dotOn);
void InsertShapeToDisplay(TCrd * crd, unsigned char * arr, int cArr, bool insert);
void ShowDisplayAndClear(TCrd * crd_, unsigned char * shape, int cntShape);
void InsertStringToDisplay(TCrd * crd_ ,char * str);
int ShiftRightOneBit(bool stop,  bool loop);
int ChecktDubleChar(char ch);
int GetLenStr(char *str);
void ShiftLongString(char * str);
void ClearDisplay(void);
int GetWidthShapeSegment(unsigned char * fig);

#endif	/* DISPLAY_H */