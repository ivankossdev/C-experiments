#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include "obj.h"


int main(int argc, char* argv[]) {
	system("echo -e \e[?25l");
	system("echo -e \e[?25h");
	system("clear");
	TObj rect;
	TMov moveRect = { false, false, false, false};
	ClearMap();
	ShowMap();
	usleep(500000);
	system("clear");
	MovieObj(&rect, &moveRect);
	
	return 0;
}
