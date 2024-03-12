#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "draw.h"
#include "simvol_handler.h"
#include "font.h"


int main(int argc, char** argv) {
	system("clear");
	TCharPosition charPos;
	InitFrame(yR, xR);
	PrintStringOneBySimvol(":- 01234567890.:- 01234567890.:- 01234567890.", true, &charPos);

	SlowFilling('+', false);
	SlowFilling('-', false);
	SlowFilling(' ', false);

	char string[32] = {'0'};
	strcpy(string, "12:50:59");
	InitFrame(yR, xR);
	StringBuilder(string, 4, 1);
	DrawObj();

	printf("Done\n");

	return 0;
}