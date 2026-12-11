#include <stdio.h>

#include "draw.h"

char pic[PIC_H][PIC_W + 1] = {0};

/* Видимый кадр: не больше BASE_W×BASE_H в пересчёте на масштаб,
   может быть меньше окна и стоять в его центре. */
static int frame_w = BASE_W;
static int frame_h = BASE_H;
static int frame_left;
static int frame_top;
static int frame_scale = 1;
static int frame_text_rows = TEXT_ROWS_MAX;

int FrameW(void) {
	return frame_w;
}

int FrameH(void) {
	return frame_h;
}

int FrameLeft(void) {
	return frame_left;
}

int FrameTop(void) {
	return frame_top;
}

int FrameScale(void) {
	return frame_scale;
}

int FrameTextRows(void) {
	return frame_text_rows;
}

void SetFrame(int w, int h, int left, int top, int scale, int text_rows) {
	int max_w;
	int max_h;

	if (scale < 1) {
		scale = 1;
	}
	if (scale > MAX_SCALE) {
		scale = MAX_SCALE;
	}
	if (text_rows < 1) {
		text_rows = 1;
	}
	if (text_rows > TEXT_ROWS_MAX) {
		text_rows = TEXT_ROWS_MAX;
	}

	max_w = BASE_W * scale;
	max_h = BASE_H * scale;

	if (w < 3) {
		w = 3;
	}
	if (h < 3) {
		h = 3;
	}
	if (w > max_w) {
		w = max_w;
	}
	if (h > max_h) {
		h = max_h;
	}

	frame_w = w;
	frame_h = h;
	frame_left = left < 0 ? 0 : left;
	frame_top = top < 0 ? 0 : top;
	frame_scale = scale;
	frame_text_rows = text_rows;
}

void DrawObj(void) {
	int y;

	/* Абсолютное позиционирование на каждую строку: кадр может стоять
	   в центре окна и никогда не вызывает прокрутку терминала. */
	for (y = 0; y < frame_h; y++) {
		printf("\033[%d;%dH", frame_top + y + 1, frame_left + 1);
		fwrite(pic[y], 1, (size_t) frame_w, stdout);
	}
}

void InitFrame(void) {
	int x, y;

	/* Полная очистка буфера + терминаторы. */
	for (y = 0; y < PIC_H; y++) {
		for (x = 0; x < PIC_W; x++) {
			pic[y][x] = ' ';
		}
		pic[y][PIC_W] = '\0';
	}

	/* Рамка текущего кадра. */
	for (x = 0; x < frame_w; x++) {
		pic[0][x] = '#';
		pic[frame_h - 1][x] = '#';
	}
	for (y = 0; y < frame_h; y++) {
		pic[y][0] = '#';
		pic[y][frame_w - 1] = '#';
	}
}
