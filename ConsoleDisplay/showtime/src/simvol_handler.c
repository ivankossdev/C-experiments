#include <stddef.h>
#include <string.h>

#include "draw.h"
#include "font.h"
#include "simvol_handler.h"

/* Геометрия крупного глифа при масштабе 1 (умножается на FrameScale()). */
#define GLYPH_W 5 /* ширина глифа */
#define GLYPH_ROWS 7 /* значимых строк глифа (в массиве 8-я запись — 0x00) */
#define GLYPH_BITS 5	 /* значимых бит в строке глифа */
#define GLYPH_X_OFFSET 2 /* левый отступ внутри клетки символа */
#define CELL_W 6 /* шаг по X между символами (5 глиф + 1 зазор) */

/* Компактный шрифт 3×5 — только для очень маленьких окон. */
#define SMALL_GLYPH_W 3
#define SMALL_GLYPH_ROWS 5
#define SMALL_GLYPH_BITS 3
#define SMALL_X_OFFSET 1
#define SMALL_CELL_W 4

/* Выбранный шрифт: 0 — крупный 5×7, 1 — компактный 3×5. */
static int small_font;

int CellWidth(void) {
	return CELL_W;
}

int GlyphHeight(void) {
	return GLYPH_ROWS;
}

int SmallCellWidth(void) {
	return SMALL_CELL_W;
}

int SmallGlyphHeight(void) {
	return SMALL_GLYPH_ROWS;
}

void SetSmallFont(int small) {
	small_font = small ? 1 : 0;
}

int IsSmallFont(void) {
	return small_font;
}

/* Метрики текущего шрифта. */
static int GlyphW(void) {
	return small_font ? SMALL_GLYPH_W : GLYPH_W;
}

static int GlyphRows(void) {
	return small_font ? SMALL_GLYPH_ROWS : GLYPH_ROWS;
}

static int GlyphBits(void) {
	return small_font ? SMALL_GLYPH_BITS : GLYPH_BITS;
}

static int CellW(void) {
	return small_font ? SMALL_CELL_W : CELL_W;
}

static int XOffset(void) {
	return small_font ? SMALL_X_OFFSET : GLYPH_X_OFFSET;
}

/* Компактный шрифт всегда 1×; крупный масштабируется по FrameScale(). */
static int TextScale(void) {
	return small_font ? 1 : FrameScale();
}

static const uint8_t *GlyphOf(char sym) {
	return small_font ? FontGetSmall(sym) : FontGet(sym);
}

/*
 * Верхняя строка текстового блока row (0..FrameTextRows()-1).
 * Промежутки между строками распределяются поровну, но не больше
 * двух клеток на масштаб; остаток делится поровну сверху и снизу.
 * Для кадра 100×26 это даёт привычные 1, 9, 17.
 */
static int RowBaseY(int row) {
	int scale = TextScale();
	int rows = FrameTextRows();
	int glyph_h = GlyphRows() * scale;
	int interior_h = FrameH() - 2;
	int total = rows * glyph_h;
	int max_gap = 2 * scale;
	int gap = 0;
	int block;
	int top;

	if (rows > 1) {
		gap = (interior_h - total) / (rows - 1);
		if (gap > max_gap) {
			gap = max_gap;
		}
	}
	if (gap < 0) {
		gap = 0;
	}

	block = total + (rows - 1) * gap;
	top = INTERIOR_TOP + (interior_h - block) / 2;
	if (top < INTERIOR_TOP) {
		top = INTERIOR_TOP;
	}

	return top + row * (glyph_h + gap);
}

/* Рисует глиф с левым верхним пикселем (x0, y0), если он целиком влезает
   во внутреннюю область текущего кадра. При масштабе > 1 каждый пиксель
   глифа занимает квадрат scale×scale. */
static void DrawGlyphAt(const uint8_t *s, int x0, int y0) {
	int scale = TextScale();
	int glyph_w = GlyphW() * scale;
	int glyph_h = GlyphRows() * scale;
	int right = FrameW() - 2;
	int bottom = FrameH() - 2;
	int gx, gy, dx, dy;

	if (s == NULL)
		return;
	if (x0 < INTERIOR_LEFT || x0 + glyph_w - 1 > right)
		return;
	if (y0 < INTERIOR_TOP || y0 + glyph_h - 1 > bottom)
		return;

	for (gy = 0; gy < GlyphRows(); gy++) {
		for (gx = 0; gx < GlyphW(); gx++) {
			char px = ((s[gy] >> (GlyphBits() - 1 - gx)) & 0x01) ? '@' : ' ';
			for (dy = 0; dy < scale; dy++) {
				for (dx = 0; dx < scale; dx++) {
					pic[y0 + gy * scale + dy][x0 + gx * scale + dx] = px;
				}
			}
		}
	}
}

void AddSimvol(const uint8_t *s, int col, int row) {
	int scale = TextScale();

	if (s == NULL)
		return;
	if (col < 0 || row < 0)
		return;
	if (row >= FrameTextRows())
		return;

	DrawGlyphAt(s, col * CellW() * scale + XOffset() * scale, RowBaseY(row));
}

void SetSimvolPosition(char num, int col, int row) {
	const uint8_t *bits = GlyphOf(num);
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
 * len*CELL-scale (зазор после последнего глифа не нужен), поэтому
 * строки нечётной длины не уезжают влево на половину клетки.
 */
void StringBuilderCentered(const char *str, int row) {
	int len, i, x, scale, cell;
	int interior_w;
	int text_w;

	if (str == NULL)
		return;
	if (row < 0 || row >= FrameTextRows())
		return;

	len = (int) strlen(str);
	if (len <= 0)
		return;

	scale = TextScale();
	cell = CellW() * scale;
	interior_w = FrameW() - 2;
	text_w = len * cell - scale;
	if (text_w > interior_w)
		return;

	x = INTERIOR_LEFT + (interior_w - text_w) / 2;
	for (i = 0; i < len; i++) {
		DrawGlyphAt(GlyphOf(str[i]), x + i * cell, RowBaseY(row));
	}
}
