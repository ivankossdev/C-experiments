#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "array_handler.h"
#include "font.h"


char pic[yR][xR] = {0};

void DrawObj(void){
	int i;
	
	for(i = 0; i < yR; i++){
		printf("%s\n", pic[i]);
	}
}

void Filling(int _y, int _x, char simv, int row){
	int x, y, endString, inX, inY; 
	
	endString = _x - 1;
	
	// Внутренние координаты поля без рамки 
	if(row == 0){
		
		inY = _y - 1;
	}
	else{
		// Установкастроки для закрашивания сверху 
		inY = row + 1;
	}
	
	inX = _x - 2;
	
	for(y = 1; y < inY; y++){
		for(x = 1; x < inX; x++ ){
			pic[y][x] = simv;
			if (x == endString) pic[y][x] = '\0';
		}
	}
}

void InitFrame(int _y, int _x){
	int x, y, endString;
	
	endString = _x - 1;
	
	for(y = 0; y < _y; y++){
		// Init string in array
		for(x = 0; x < _x; x++ ){
			if(y == 0 || y == _y - 1 || x == 0 || x == endString - 1){
				pic[y][x] = '#';
			}
			else{
				pic[y][x] = ' ';
			}
			
			if (x == endString) pic[y][x] = '\0';
		}
	}
}

void AddSimvol(const int *s, int posX, int posY){
	int xCoord, yCoord, _posX, _posY, shift, dataShiftResult, arrayLine;
	
	posX *= 6; //Set position simvol X coord
	_posX = posX + 5; 
	
	posY *= 9;

	if(posY == 0) posY = 1;
	if (posY == 18) posY -= 1; 
	_posY = posY + 7;
	
	for(yCoord = posY, shift = 4, arrayLine = 0; yCoord <= _posY; yCoord++, arrayLine++){
	//	printf("posY = %d _posY = %d \n", posY, _posY);
		for(xCoord = posX + 1; xCoord <= _posX; xCoord++ ){
			dataShiftResult = (s[arrayLine] >> shift) & 0x01;
			if(dataShiftResult == 1){
				pic[yCoord][xCoord] = '@';
			}
			else{
				pic[yCoord][xCoord] = ' ';
			}
			shift--; 
		}
		shift = 4;
	}
}

void TestSimvol(int *s){
	int i, _i, d;
	
	for(i = 0; i < 8; i++){
		for(_i = 6; _i >= 0; _i--){
			d = (s[i] >> _i) & 0x1;
			if (d) printf("@");
			else printf(" ");
		}
		printf("\n");
	}
}

void SimvolBuilder(int num, int posX, int posY){
	
	switch(num){
		case 0:  AddSimvol(simvol_0, posX, posY); break;
		case 1:  AddSimvol(simvol_1, posX, posY); break;
		case 2:  AddSimvol(simvol_2, posX, posY); break;
		case 3:  AddSimvol(simvol_3, posX, posY); break;
		case 4:  AddSimvol(simvol_4, posX, posY); break;
		case 5:  AddSimvol(simvol_5, posX, posY); break;
		case 6:  AddSimvol(simvol_6, posX, posY); break;
		case 7:  AddSimvol(simvol_7, posX, posY); break;
		case 8:  AddSimvol(simvol_8, posX, posY); break;
		case 9:  AddSimvol(simvol_9, posX, posY); break;
	}
}

void Animate(void){
	int state, step, counter;
		state = 3;
		do{
		if (state == 1){
				
				state = 2;
				InitFrame(yR, xR);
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

}

