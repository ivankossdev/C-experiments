#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>


#define xR 50 //Lenght
#define yR 20 //Weight

char pic[yR][xR] = {0};
void InitRect(int w, int h);

int main(int argc, char** argv) {
	
	int x, y, i;
	
	InitRect(yR, xR);
	
	for(i = 0; i < yR; i++){
			printf("%s\n", pic[i]);
	}
	
	return 0;
}

void InitRect(int _y, int _x){
	int x, y;
	for(y = 0; y < _y; y++){
		// Init string in array
		for(x = 0; x < _x; x++){
			pic[y][x] = '*';
			if (x == _x - 1) pic[y][x] = '\0';
		}
	}
}

void MoveXY(int x, int y){
	COORD pos;
	pos.X = x;
	pos.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}
