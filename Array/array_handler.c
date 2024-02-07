#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "array_handler.h"


char pic[yR][xR] = {0};

void PrintObj(void){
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

void DrawSimvol(int *s, int posX, int posY){
	int x, y, _posX, i, d;
	
	posX *= 5; //Set position simvol 
	_posX = posX + 5; 
	
	
	for(y = 1, i = 0; y <= 8; y++){
		 
		for(x = posX + 1; x <= _posX; x++ ){
			
			d = (s[y] >> i) & 0x01;
			printf("i = %d %d\n", i, d);
			if(d == 1){
				pic[y][x] = '@';
			}
			else{
				pic[y][x] = '*';
			}
			i++;
		}
		i= 0; 
	}
	
}

void TestSivol(int s){
	int i;
	
	for(i = 0; i < 8; i++){
		printf("%d\n", (s >> i) & 0x01);
	}
	
}












