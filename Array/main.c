#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>
#include "array_handler.h"
#include "font.h"



int main(int argc, char** argv) {
	
	int x, y, state, step, counter, i;
	state = 1;

	for(i = 0; i < 10; i++){
		TestSimvol(SimvolBuilder(i));
		Sleep(250);
		system("cls");
	}
	
	InitFrame(yR, xR);
	AddSimvol(simvol_0, 0, 0);
	AddSimvol(simvol_1, 1, 0);
	AddSimvol(simvol_2, 2, 0);
	AddSimvol(simvol_3, 0, 1);
	AddSimvol(simvol_4, 1, 1);
	AddSimvol(simvol_5, 2, 1);
	AddSimvol(simvol_6, 0, 2);
	AddSimvol(simvol_7, 1, 2);
	AddSimvol(simvol_8, 2, 2);
	AddSimvol(simvol_9, 3, 2);
	DrawObj();
	Sleep(1000);
	system("cls");
	
	for(i = 0; i < 15; i++){
		
		AddSimvol(simvol_0, i, 0);
		AddSimvol(simvol_1, i, 1);
		AddSimvol(simvol_2, i, 2);
		DrawObj();
		if(i == 14) Sleep(1000);
		else Sleep(75);
		system("cls");
	}
	
	do{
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

