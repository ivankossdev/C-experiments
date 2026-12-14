#include "layout.h"

#include "draw.h"
#include "simvol_handler.h"

/* Даты — 10 символов, самый длинный день недели — 9, время — 8. */
int LayoutWidestChars(int text_rows) {
	if (text_rows >= TEXT_ROWS_MAX) {
		return 10;
	}
	if (text_rows == 2) {
		return 9;
	}
	return 8;
}

/* Две рамки, по одному пробелу от них и сам текст. */
int LayoutMinWidth(int scale, int text_rows, int small) {
	int chars;

	if (small) {
		return 2 + 2 + 8 * SmallCellWidth() - 1;
	}

	chars = LayoutWidestChars(text_rows);
	return 2 + 2 + scale * (chars * CellWidth() - 1);
}

int LayoutMinHeight(int scale, int text_rows, int small) {
	if (small) {
		return 2 + SmallGlyphHeight();
	}
	return 2 + text_rows * GlyphHeight() * scale;
}

int LayoutPick(int cols, int rows, int *scale, int *text_rows, int *small) {
	int s, r;

	for (s = MAX_SCALE; s >= 1; s--) {
		for (r = TEXT_ROWS_MAX; r >= 1; r--) {
			/* Зум 2× включаем только для полной раскладки из трёх строк. */
			if (s > 1 && r < TEXT_ROWS_MAX) {
				continue;
			}
			if (cols >= LayoutMinWidth(s, r, 0) && rows >= LayoutMinHeight(s, r, 0)) {
				*scale = s;
				*text_rows = r;
				*small = 0;
				return 1;
			}
		}
	}

	/* Крупный шрифт не влез — пробуем компактный 3×5 с одним временем. */
	if (cols >= LayoutMinWidth(1, 1, 1) && rows >= LayoutMinHeight(1, 1, 1)) {
		*scale = 1;
		*text_rows = 1;
		*small = 1;
		return 1;
	}

	return 0;
}
