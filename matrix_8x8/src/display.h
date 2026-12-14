#ifndef DISPLAY_H
#define	DISPLAY_H

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include "shape.h"
#include "font.h"

/* Геометрия дисплея: 4 сегмента по 8x8, выложенные в строку. */
#define DISPLAY_WIDTH 32
#define DISPLAY_HEIGHT 8
#define BYTES_PER_ROW (DISPLAY_WIDTH / 8)
#define SIZE (DISPLAY_HEIGHT * BYTES_PER_ROW)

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
int ShiftRightOneBit(bool stop,  bool loop);
int ChecktDubleChar(char ch);
int GetLenStr(char *str);
void ShiftLongString(char * str);
void ClearDisplay(void);
int GetWidthShapeSegment(unsigned char * fig);

#endif	/* DISPLAY_H */