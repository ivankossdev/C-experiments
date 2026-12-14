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
int LayoutMinWidth(int scale, int text_rows) {
	int chars = LayoutWidestChars(text_rows);

	return 2 + 2 + scale * (chars * CellWidth() - 1);
}

int LayoutMinHeight(int scale, int text_rows) {
	return 2 + text_rows * GlyphHeight() * scale;
}

int LayoutPick(int cols, int rows, int *scale, int *text_rows) {
	int s, r;

	for (s = MAX_SCALE; s >= 1; s--) {
		for (r = TEXT_ROWS_MAX; r >= 1; r--) {
			/* Зум 2× включаем только для полной раскладки из трёх строк. */
			if (s > 1 && r < TEXT_ROWS_MAX) {
				continue;
			}
			if (cols >= LayoutMinWidth(s, r) && rows >= LayoutMinHeight(s, r)) {
				*scale = s;
				*text_rows = r;
				return 1;
			}
		}
	}
	return 0;
}
