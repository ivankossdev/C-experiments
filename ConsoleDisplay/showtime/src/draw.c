#include <stdio.h>

#include "draw.h"

char pic[yR][xR + 1] = {0};

/* Видимый кадр: не больше буфера, но может быть меньше окна терминала. */
static int frame_w = xR;
static int frame_h = yR;

int FrameW(void) {
	return frame_w;
}

int FrameH(void) {
	return frame_h;
}

void SetFrameSize(int w, int h) {
	if (w < 3) {
		w = 3;
	}
	if (h < 3) {
		h = 3;
	}
	if (w > xR) {
		w = xR;
	}
	if (h > yR) {
		h = yR;
	}

	frame_w = w;
	frame_h = h;
}

void DrawObj(void) {
	int y;

	/* Без '\n' после последней строки: иначе на терминале высотой ровно
	   frame_h строк курсор уходит за нижнюю границу и экран прокручивается. */
	for (y = 0; y < frame_h; y++) {
		fwrite(pic[y], 1, (size_t) frame_w, stdout);
		if (y + 1 < frame_h) {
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

	/* Рамка текущего размера. */
	for (x = 0; x < frame_w; x++) {
		pic[0][x] = '#';
		pic[frame_h - 1][x] = '#';
	}
	for (y = 0; y < frame_h; y++) {
		pic[y][0] = '#';
		pic[y][frame_w - 1] = '#';
	}
}
