#include <stdio.h>
#include <string.h>
#include "rect.h" 

#pragma warning(disable : 4996)


TCoord point;
char rectangle[height][width + 1] = { '0' };

void CreateRectangle(void) {

	for (int i = 0; i < width; i++) {
		rectangle[0][i] = '#';
		rectangle[1][i] = ' ';
		if (i == 0 || i == width - 1) rectangle[1][i] = '#';
	}

	rectangle[0][width] = '\0';
	rectangle[1][width] = '\0';

	for (int i = 1; i < height; i++) {
		strncpy(rectangle[i], rectangle[1], width);
		if (i == height - 1) strncpy(rectangle[i], rectangle[0], width);
	}
}

void SetObj(TCoord* pnt, int x, int y) {
	pnt->x = x;
	pnt->y = y;
	rectangle[pnt->x][pnt->y] = '*';
}

void Draw(void) {
	for (int i = 0; i < height; i++) {
		printf("%s\n", rectangle[i]);
	}
}

void ClearRectangle(void) {
	for (int y = 1; y < height - 1; y++)
		for (int x = 1; x < width - 1; x++)
			rectangle[y][x] = ' ';
}