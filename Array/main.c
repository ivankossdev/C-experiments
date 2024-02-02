#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>


#define xR 100 //Lenght
#define yR 29 //Weight

char pic[yR][xR] = {0};
void InitFrame(int w, int h);
void Filling(int _y, int _x, char simv, int row);
void PrintObj(void);

int main(int argc, char** argv) {
	
	int x, y, state, step, counter;
	
	state = 1;
	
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
				PrintObj();
				Sleep(10);
				system("cls");
				if (step == yR - 1) state = 1;
			} while (state == 3);
			Filling(yR, xR, '-', 0);
		}
		PrintObj();
		printf("\n%d", counter);
		Sleep(1000);
		system("cls");
		counter++;
	}while(counter < 10); 
	
	printf("For exit push 'e'");
	if (getch() == 'e') return 0;
	
}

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

void MoveXY(int x, int y){
	COORD pos;
	pos.X = x;
	pos.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}
