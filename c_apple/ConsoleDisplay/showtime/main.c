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
	InitFrame(yR, xR);
	AddStringTopic("Exit CTRL+C", 1);
	for(; ; ){
		ShowTime(time(NULL));
		DrawObj();
		usleep(100000);
		system("clear");
		
	}

	return 0;
}