#ifndef EXP_FUNC_H
#define	EXP_FUNC_H

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include "shape.h"
#include "font.h"
#include "display.h"

void PrintFig(const unsigned char * fig);
void TestShiftOneShape(void);
void TestRunString(const char *str);
void PrintAndHideString(const char *str);

#endif	/* EXP_FUNC_H */
