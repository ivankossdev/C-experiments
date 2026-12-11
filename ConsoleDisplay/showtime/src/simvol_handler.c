#include <stddef.h>
#include <string.h>

#include "draw.h"
#include "font.h"
#include "simvol_handler.h"

/* Геометрия символа в пикселях кадра */
#define GLYPH_W 5 /* ширина глифа */
#define GLYPH_ROWS 7 /* значимых строк глифа (в массиве 8-я запись — 0x00) */
#define GLYPH_BITS 5	 /* значимых бит в строке глифа */
#define GLYPH_X_OFFSET 2 /* левый отступ внутри клетки символа */
#define CELL_W 6 /* шаг по X между символами (5 глиф + 1 зазор) */

/* Текстовых строк в кадре три; их координаты зависят от высоты кадра. */
#define TEXT_ROWS 3

/* Верхняя строка текстового блока row для текущей высоты кадра.
   Промежутки распределяются поровну, остаток уходит вниз: для кадра
   высотой 26 получаются привычные 1, 9, 17, для 24 — 1, 9, 16. */
static int RowBaseY(int row) {
	int spare = FrameH() - (2 + TEXT_ROWS * GLYPH_ROWS);
	int y = INTERIOR_TOP;
	int r;

	for (r = 0; r < row; r++) {
		y += GLYPH_ROWS;
		if (spare > 0) {
			y += 1;
			spare--;
		}
	}

	return y;
}

/* Рисует глиф с левым верхним пикселем (x0, y0), если он целиком влезает
   во внутреннюю область текущего кадра. */
static void DrawGlyphAt(const int *s, int x0, int y0) {
	int gx, gy;
	int right = FrameW() - 2;
	int bottom = FrameH() - 2;

	if (s == NULL)
		return;
	if (x0 < INTERIOR_LEFT || x0 + GLYPH_W - 1 > right)
		return;
	if (y0 < INTERIOR_TOP || y0 + GLYPH_ROWS - 1 > bottom)
		return;

	for (gy = 0; gy < GLYPH_ROWS; gy++) {
		for (gx = 0; gx < GLYPH_W; gx++) {
			int bit = (s[gy] >> (GLYPH_BITS - 1 - gx)) & 0x01;
			pic[y0 + gy][x0 + gx] = bit ? '@' : ' ';
		}
	}
}

void AddSimvol(const int *s, int col, int row) {
	if (s == NULL)
		return;
	if (col < 0 || row < 0)
		return;
	if (row >= TEXT_ROWS)
		return;

	DrawGlyphAt(s, col * CELL_W + GLYPH_X_OFFSET, RowBaseY(row));
}

void SetSimvolPosition(char num, int col, int row) {
	const int *bits = FontGet(num);
	if (bits != NULL) {
		AddSimvol(bits, col, row);
	}
}

void StringBuilder(const char *str, int col, int row) {
	int i, len;

	if (str == NULL)
		return;

	len = (int) strlen(str);
	for (i = 0; i < len; i++) {
		SetSimvolPosition(str[i], col + i, row);
	}
}

/*
 * Центрирует строку по пикселям, а не по клеткам: ширина надписи —
 * len*CELL_W-1 (зазор после последнего глифа не нужен), поэтому строки
 * нечётной длины не уезжают влево на половину клетки.
 */
void StringBuilderCentered(const char *str, int row) {
	int len, i, x;
	int interior_w = FrameW() - 2;
	int text_w;

	if (str == NULL)
		return;
	if (row < 0 || row >= TEXT_ROWS)
		return;

	len = (int) strlen(str);
	if (len <= 0)
		return;

	text_w = len * CELL_W - 1;
	if (text_w > interior_w)
		return;

	x = INTERIOR_LEFT + (interior_w - text_w) / 2;
	for (i = 0; i < len; i++) {
		DrawGlyphAt(FontGet(str[i]), x + i * CELL_W, RowBaseY(row));
	}
}
