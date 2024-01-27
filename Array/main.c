#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>


#define xR 21
#define yR 10

char pic[yR][xR] = {0};

int main(int argc, char** argv) {
	
	int x, y, i;
	sprintf(pic[0], "++++++++++++++++++++");
	sprintf(pic[1], "1111111111");
	
	Print(pic[0], xR, 0);
	Print(pic[1], xR, 1);
		
	return 0;
}

void Print(char* a, int len, int row){
	int i;
	
	for(i = 0; i < len; i++){
		printf("%d ", pic[row][i]);
	}
	printf("\n");
	
}

void MoveXY(int x, int y){
	COORD pos;
	pos.X = x;
	pos.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}
