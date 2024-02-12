#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>
#include "array_handler.h"
#include "font.h"



int main(int argc, char** argv) {
	
//	int x, y, state, step, counter, i;
//	state = 1;
	int i, x, y, state, step, counter, column, row;
	

	
//	for(i = 0; i < 10; i++){
//		TestSimvol(SimvolBuilder(i));
//		InitFrame(yR, xR);
//		AddSimvol(SimvolBuilder(i), 0, 0);
//		AddSimvol(SimvolBuilder(i), 1, 0);
//		AddSimvol(SimvolBuilder(i), 2, 0);
//		AddSimvol(SimvolBuilder(i), 0, 1);
//		AddSimvol(SimvolBuilder(i), 1, 1);
//		AddSimvol(SimvolBuilder(i), 2, 1);
//		DrawObj();
//		Sleep(250);
//		system("cls");
//	}
	
//	InitFrame(yR, xR);
//	AddSimvol(SimvolBuilder(0), 0, 0);
//	AddSimvol(SimvolBuilder(1), 1, 0);
//	AddSimvol(SimvolBuilder(2), 2, 0);
//	AddSimvol(SimvolBuilder(3), 0, 1);
//	AddSimvol(SimvolBuilder(4), 1, 1);
//	AddSimvol(SimvolBuilder(5), 2, 1);
//	AddSimvol(SimvolBuilder(6), 0, 2);
//	AddSimvol(SimvolBuilder(7), 1, 2);
//	AddSimvol(SimvolBuilder(8), 2, 2);
//	AddSimvol(SimvolBuilder(9), 3, 2);
//	DrawObj();
//	Sleep(1000);
//	system("cls");
//	
	for(i = 0; i < 15; i++){
		
		AddSimvol(simvol_0, i, 0);
		AddSimvol(simvol_1, i, 1);
		AddSimvol(simvol_2, i, 2);
		DrawObj();
		if(i == 14) Sleep(1000);
		else Sleep(75);
		system("cls");
	}
	InitFrame(yR, xR);
//	for(row = 0; row < 3; row++){
//		for(column = 0; column < 3; column++){
//			for(i = 0; i < 3; i++){
//				AddSimvol(SimvolBuilder(i), column, row);
//				DrawObj();
//				Sleep(50);
//				system("cls");
//			}
//		}	
//	}
//	InitFrame(yR, xR);
	state = 1;
	do{
		printf("state %d", state);
		if (state == 1){
			InitFrame(yR, xR);
			state = 2;
		}
		else if (state == 2){
			Filling(yR, xR, '+', 0);
			state = 3;
		}
		else if (state == 3){
			step = 1;
			do{
				Filling(yR, xR, ' ', step);
				step++;
				DrawObj();
				Sleep(10);
				system("cls");
				if (step == yR - 1) state = 1;
			} while (state == 3);
			Filling(yR, xR, '-', 0);
		}
		DrawObj();
		Sleep(1000);
		system("cls");
		counter++;
	}while(counter < 4); 
	printf("For exit press any key");
	getch();
	return 0;
}

