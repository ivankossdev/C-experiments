#include <stddef.h>
#include <string.h>

#include "draw.h"
#include "font.h"
#include "simvol_handler.h"

/* Геометрия символа в пикселях кадра */
#define GLYPH_W 5	 /* ширина глифа */
#define GLYPH_ROWS 7 /* значимых строк глифа (5×7) */
#define GLYPH_DATA_ROWS 8 /* записей в массиве глифа: 7 строк + завершающий 0x00 */
#define GLYPH_BITS 5	 /* значимых бит в строке глифа */
#define GLYPH_X_OFFSET 2 /* левый отступ внутри клетки символа */
#define CELL_W 6 /* шаг по X между символами (5 глиф + 1 зазор) */

/* Раскладка текстовых строк: верхний пиксель каждой из трёх строк. */
#define TEXT_ROWS 3
static const int ROW_BASE_Y[TEXT_ROWS] = {1, 9, 17};

/* Сколько символов влезает в одну текстовую строку кадра.
   Выводится из геометрии: (правый край - отступ - ширина глифа + 1) / шаг + 1 */
#define MAX_TEXT_COLS ((INTERIOR_RIGHT - GLYPH_X_OFFSET - GLYPH_W + 1) / CELL_W + 1)

void AddSimvol(const int *s, int col, int row) {
	int gx, gy, x0, y0;

	if (s == NULL)
		return;
	if (col < 0 || row < 0)
		return;
	if (row >= TEXT_ROWS)
		return;

	x0 = col * CELL_W + GLYPH_X_OFFSET;
	y0 = ROW_BASE_Y[row];

	/* Глиф должен уместиться во внутренней области целиком.
	   В массиве GLYPH_DATA_ROWS записей, но последняя — 0x00, поэтому
	   влезание и отрисовку считаем по GLYPH_ROWS значимым строкам. */
	if (x0 < INTERIOR_LEFT)
		return;
	if (x0 + GLYPH_W - 1 > INTERIOR_RIGHT)
		return;
	if (y0 < INTERIOR_TOP)
		return;
	if (y0 + GLYPH_ROWS - 1 > INTERIOR_BOTTOM)
		return;

	for (gy = 0; gy < GLYPH_ROWS; gy++) {
		for (gx = 0; gx < GLYPH_W; gx++) {
			int bit = (s[gy] >> (GLYPH_BITS - 1 - gx)) & 0x01;
			pic[y0 + gy][x0 + gx] = bit ? '@' : ' ';
		}
	}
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

void StringBuilderCentered(const char *str, int row) {
	int len, col;

	if (str == NULL)
		return;

	len = (int) strlen(str);
	if (len <= 0 || len > MAX_TEXT_COLS)
		return;

	col = (MAX_TEXT_COLS - len) / 2;
	StringBuilder(str, col, row);
}
