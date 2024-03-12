#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include "draw.h"
#include "simvol_handler.h"
#include "font.h"

void ShowTime(time_t mytime){
    struct tm *now = localtime(&mytime);
    char str[20];
    strftime(str, sizeof(str), "%T", now);
	StringBuilder(str, 4, 1);
    
}

int main(int argc, char** argv) {
	system("clear");
	system("echo -e \e[?25l");
	TCharPosition charPos;
	InitFrame(yR, xR);
	PrintStringOneBySimvol(":- 01234567890.:- 01234567890.:- 01234567890.", true, &charPos);

	// SlowFilling('+', false);
	// SlowFilling('-', false);
	SlowFilling(' ', false);


	for(int i = 0; i < 10; i++){
		ShowTime(time(NULL));
		DrawObj();
		sleep(1);
		system("clear");
	}
	SlowFilling(' ', false);
	
	system("echo -e \e[?25h");
	system("clear");
	printf("Done\n");

	return 0;
}