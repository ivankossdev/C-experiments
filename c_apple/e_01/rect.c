#include <stdio.h>
#include <string.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include "rect.h" 

TCoord point;
char rectangle[height][width] = { '0' };

void CreateRectangle(void) {

	for (int i = 0; i < width; i++) {
		rectangle[0][i] = '#';
		rectangle[1][i] = ' ';
		if (i == 0 || i == width - 2) rectangle[1][i] = '#';
	}

	rectangle[0][width - 1] = '\0';
	rectangle[1][width - 1] = '\0';

	for (int i = 2; i < height; i++) {
		strncpy(rectangle[i], rectangle[1], width);
		if (i == height - 1) strncpy(rectangle[i], rectangle[0], width);
	}
}

TCoord oldPoint;
void SetObj(TCoord * pnt, char ch) {
	rectangle[pnt->y][pnt->x] = ch;
}

void Draw(void) {
	for (int i = 0; i < height; i++) {
		printf("%s\n", rectangle[i]);
	}
}

void ClearRectangle(void) {
	for (int y = 1; y < height - 1; y++)
		for (int x = 1; x < width - 2; x++)
			rectangle[y][x] = ' ';
}


void Movie(void){
	TCoord oldPoint;
	int xCoord = 8; 
	bool en = true;
	do{
		oldPoint = point;
		point.x = xCoord;
		point.y = 4;
		if(rectangle[point.y][point.x] == '#')
			point = oldPoint;
		SetObj(&point, '*');
		Draw();
		usleep(500000);
		system("clear");
		ClearRectangle();
		xCoord++;
		if(xCoord == width - 1 ) en = false;

	} while(en);
}