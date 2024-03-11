#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "draw.h"
#include "simvol_handler.h"
#include "font.h"


int main(int argc, char** argv) {

	TCharPosition charPos;
	InitFrame(yR, xR);
	PrintStringOneBySimvol(":45634512000009:83412367676543:1234567890123456", &charPos);

	SlowFilling('+', 0);
	SlowFilling('-', 0);
	SlowFilling(' ', 0);
	char string[32] = {'0'};
	strcpy(string, "12:50:59 00 11");
	InitFrame(yR, xR);
	StringBuilder(string);
	DrawObj();

	printf("Done\n");

	return 0;
}

