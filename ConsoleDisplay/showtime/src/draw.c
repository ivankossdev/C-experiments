#include <stdio.h>

#include "draw.h"

char pic[yR][xR + 1] = {0};

void DrawObj(void) {
	int y;

	/* Без '\n' после последней строки: иначе на терминале высотой ровно
	   yR строк курсор уходит за нижнюю границу и экран прокручивается. */
	for (y = 0; y < yR; y++) {
		fputs(pic[y], stdout);
		if (y + 1 < yR) {
			putchar('\n');
		}
	}
}

void InitFrame(void) {
	int x, y;

	/* Полная очистка буфера + терминаторы. */
	for (y = 0; y < yR; y++) {
		for (x = 0; x < xR; x++) {
			pic[y][x] = ' ';
		}
		pic[y][xR] = '\0';
	}

	/* Рамка. */
	for (x = 0; x < xR; x++) {
		pic[0][x] = '#';
		pic[yR - 1][x] = '#';
	}
	for (y = 0; y < yR; y++) {
		pic[y][0] = '#';
		pic[y][xR - 1] = '#';
	}
}
