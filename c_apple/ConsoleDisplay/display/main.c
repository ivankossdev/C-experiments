#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "draw.h"
#include "simvol_handler.h"
#include "font.h"

int main(int argc, char** argv) {
	system("clear");
	system("echo -e \e[?25l");
	TCharPosition charPos;
	InitFrame(yR, xR);
	PrintStringOneBySimvol(":- 01234567890.:- 01234567890.:- 01234567890.", true, &charPos);

	SlowFilling('+', false);
	SlowFilling('-', false);
	SlowFilling(' ', false);
	
	system("echo -e \e[?25h");
	system("clear");
	printf("Done\n");

	return 0;
}