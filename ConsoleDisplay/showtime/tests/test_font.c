#include "tests.h"

#include "draw.h"
#include "font.h"
#include "simvol_handler.h"

void test_font(void) {
	const int *seen[0x7f];
	int seen_n = 0;
	int c, row, col;

	for (c = 0x20; c <= 0x7e; c++) {
		const int *g = FontGet((char) c);
		int ink = 0;
		int dup = 0;

		CHECK(g != NULL);
		if (g == NULL) {
			continue;
		}

		for (row = 0; row < 7; row++) {
			CHECK(g[row] >= 0 && g[row] <= 0x1f);
			for (col = 0; col < 5; col++) {
				ink += (g[row] >> (4 - col)) & 1;
			}
		}
		CHECK(g[7] == 0);
		if (c != ' ') {
			CHECK(ink > 0);
		}

		for (row = 0; row < seen_n; row++) {
			if (seen[row] == g) {
				dup = 1;
			}
		}
		CHECK(!dup);
		if (seen_n < (int) (sizeof(seen) / sizeof(seen[0]))) {
			seen[seen_n++] = g;
		}

		/* Глиф целиком в клетке 5×7, соседние клетки не затронуты. */
		SetFrame(100, 26, 0, 0, 1, 3);
		InitFrame();
		AddSimvol(g, 0, 0);
		for (row = 0; row < 26; row++) {
			for (col = 0; col < 100; col++) {
				int inside = (row >= 1 && row <= 7 && col >= 2 && col <= 6);
				if (pic[row][col] == '@') {
					CHECK(inside);
				}
			}
		}
	}

	CHECK(FontGet((char) 0x01) == NULL);
	CHECK(FontGet((char) 0x7f) == NULL);
}
