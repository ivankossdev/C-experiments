#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>
#include "array_handler.h"
#include "font.h"



int main(int argc, char** argv) {
	
	int i, column, row;
	InitFrame(yR, xR);
	for(row = 0; row < 3; row++){
		for(column = 0; column < 15; column++){
			for(i = 0; i < 6; i++){
				SimvolBuilder(i, column, row);
				DrawObj();
				Sleep(50);
				system("cls");
			}
		}	
	}

	DrawObj();
//	Sleep(1000);
	
	SlowAnimate('+', 0);
	SlowAnimate('-', 0);
	SlowAnimate(' ', 0);
	printf("For exit press any key");
	getch();
	return 0;
}

