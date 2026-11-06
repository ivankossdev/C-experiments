#include <stdio.h>
#include "draw.h"

char pic[yR][xR] = {0};

void DrawObj(void){
	int i;

	for(i = 0; i < yR; i++){
		printf("%s\n", pic[i]);
	}
}

void InitFrame(int _y, int _x){
	int x, y, endString;

	endString = _x - 1;

	for(y = 0; y < _y; y++){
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