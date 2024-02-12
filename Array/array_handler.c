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

int *SimvolBuilder(int num){
	int *pSimv; 
	
	switch(num){
		case 0:  pSimv = simvol_0; break;
		case 1:  pSimv = simvol_1; break;
		case 2:  pSimv = simvol_2; break;
		case 3:  pSimv = simvol_3; break;
		case 4:  pSimv = simvol_4; break;
		case 5:  pSimv = simvol_5; break;
		case 6:  pSimv = simvol_6; break;
		case 7:  pSimv = simvol_7; break;
		case 8:  pSimv = simvol_8; break;
		case 9:  pSimv = simvol_9; break;
	}
	
	return pSimv;
}

