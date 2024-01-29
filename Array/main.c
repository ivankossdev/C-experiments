#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>


#define xR 51 //Lenght
#define yR 20 //Weight

char pic[yR][xR] = {0};
void InitRect(int w, int h);
void Clear(int _y, int _x);

int main(int argc, char** argv) {
	
	int x, y, i;
	
	
	while(1){
		InitRect(yR, xR);
		
		for(i = 0; i < yR; i++){
			printf("%s\n", pic[i]);
		}
		
		Sleep(1000);
		
		system("cls");
		
		Clear(yR, xR);
		for(i = 0; i < yR; i++){
			printf("%s\n", pic[i]);
		}
		
		Sleep(1000);
		
		system("cls");
	}
	return 0;
}

void Clear(int _y, int _x){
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

void InitRect(int _y, int _x){
	int x, y, endString;
	
	endString = _x - 1;
	
	for(y = 0; y < _y; y++){
		// Init string in array
		for(x = 0; x < _x; x++ ){
			if(y == 0 || y == _y - 1 || x == 0 || x == endString - 1){
				pic[y][x] = '#';
			}
			else{
				pic[y][x] = '*';
			}
			
			if (x == endString) pic[y][x] = '\0';
		}
	}
}

void MoveXY(int x, int y){
	COORD pos;
	pos.X = x;
	pos.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}
