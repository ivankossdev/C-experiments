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
	InitFrame(yR, xR);
	DrawSimvol(simvol_0, 0, 0);
	PrintObj();
	
//	for(i = 0; i < 20; i += 2){
//		
//		DrawSimvol(simvol_0, i, 0);
//		PrintObj();
//		Sleep(500);
//		system("cls");
//	}
	
//	do{
//		if (state == 1){
//			InitFrame(yR, xR);
//			state = 2;
//		}
//		else if (state == 2){
//			Filling(yR, xR, '+', 0);
//			state = 3;
//		}
//		else if (state == 3){
//			step = 1;
//			do{
//				Filling(yR, xR, ' ', step);
//				step++;
//				PrintObj();
//				Sleep(10);
//				system("cls");
//				if (step == yR - 1) state = 1;
//			} while (state == 3);
//			Filling(yR, xR, '-', 0);
//		}
//		PrintObj();
//		Sleep(1000);
//		system("cls");
//		counter++;
//	}while(counter < 4); 
//	
//	printf("For exit push 'e'");
//	if (getch() == 'e') 
		return 0;
	
}

