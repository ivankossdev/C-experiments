#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>


#define w 100
#define h 25


void InitArray(void);

char Array[w][h] = {0};

void MoveXY(int x, int y){
	COORD pos;
	pos.X = x;
	pos.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void ShowArray(void){
		int x = 0, y = 0;
	
	for(x = 0; x < h; x++){
		for(y = 0; y < w; y++){
			printf("%c", Array[y][x]);
		}
		printf("\n");
		Sleep(10);
	}
}

int main(int argc, char** argv) {
	
	InitArray();
	
	while(1){
		
		
		ShowArray();
		MoveXY(w, h - 1);
		Sleep(1000);
		system("cls");
	}
	

	return 0;
}

void InitArray(void){
	
	int x = 0, y = 0;
	
	for(x = 0; x < h; x++){
		for(y = 0; y < w; y++){
			/* Строка x == 0 || x == h-1 || y == 0 || y == w-1 задает границы прямоугольника  */
			if(x == 0 || x == h-1 || y == 0 || y == w-1){
				Array[y][x] = '#';
			}
			else{
				Array[y][x] = '.';
			}	
		}
	}
}

