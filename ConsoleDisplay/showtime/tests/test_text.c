#include "tests.h"

#include "draw.h"
#include "simvol_handler.h"

static void extent(int *minx, int *maxx, int *miny, int *maxy) {
	int x, y;

	*minx = 1000;
	*maxx = -1;
	*miny = 1000;
	*maxy = -1;

	for (y = 0; y < PIC_H; y++) {
		for (x = 0; x < PIC_W; x++) {
			if (pic[y][x] != '@') {
				continue;
			}
			if (x < *minx) {
				*minx = x;
			}
			if (x > *maxx) {
				*maxx = x;
			}
			if (y < *miny) {
				*miny = y;
			}
			if (y > *maxy) {
				*maxy = y;
			}
		}
	}
}

void test_text(void) {
	int minx, maxx, miny, maxy;

	SetSmallFont(0);

	/* 100×26: пиксельное центрирование */
	SetFrame(100, 26, 0, 0, 1, 3);
	InitFrame();
	StringBuilderCentered("2026-12-11", 0);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(minx == 20 && maxx == 77 && miny == 1 && maxy == 7);

	InitFrame();
	StringBuilderCentered("14:47:05", 1);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(minx == 27 && maxx == 72 && miny == 9 && maxy == 15);

	InitFrame();
	StringBuilderCentered("WEDNESDAY", 2);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(minx == 23 && maxx == 75 && miny == 17 && maxy == 23);

	/* 16 символов — максимум для кадра 100×26 */
	InitFrame();
	StringBuilderCentered("0123456789ABCDEF", 0);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(minx == 2 && maxx == 96);

	/* 17 символов уже не влезают */
	InitFrame();
	StringBuilderCentered("0123456789ABCDEFG", 0);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(maxx == -1);

	/* 63×23: дата влезает, 11 символов — нет */
	SetFrame(63, 23, 0, 0, 1, 3);
	InitFrame();
	StringBuilderCentered("2026-12-11", 0);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(minx == 2 && maxx == 59 && miny == 1 && maxy == 7);
	InitFrame();
	StringBuilderCentered("01234567890", 0);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(maxx == -1);

	/* 80×24: строки идут с баз 1, 8, 15 */
	SetFrame(80, 24, 0, 0, 1, 3);
	InitFrame();
	StringBuilderCentered("2026-12-11", 0);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(minx == 10 && maxx == 67 && miny == 1 && maxy == 7);
	InitFrame();
	StringBuilderCentered("8", 1);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(miny == 8 && maxy == 14);
	InitFrame();
	StringBuilderCentered("8", 2);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(miny == 15 && maxy == 21);

	/* Компакт: 2 строки в 60×25 — базы 4 и 13 */
	SetFrame(60, 25, 0, 0, 1, 2);
	InitFrame();
	StringBuilderCentered("8", 0);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(miny == 4 && maxy == 10);
	InitFrame();
	StringBuilderCentered("8", 1);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(miny == 13 && maxy == 19);

	/* Компакт: 1 строка в 55×25 — по центру, 9..15 */
	SetFrame(55, 25, 0, 0, 1, 1);
	InitFrame();
	StringBuilderCentered("8", 0);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(miny == 9 && maxy == 15);

	/* Строка вне диапазона числа строк игнорируется */
	SetFrame(100, 26, 0, 0, 1, 1);
	InitFrame();
	StringBuilderCentered("8", 1);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(maxx == -1);

	/* Зум 2×: центр и высота удваиваются */
	SetFrame(200, 52, 0, 0, 2, 3);
	InitFrame();
	StringBuilderCentered("2026-12-11", 0);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(minx == 41 && maxx == 156 && miny == 1 && maxy == 14);

	/* Компактный 3×5: только время, одна строка */
	SetSmallFont(1);
	CHECK(IsSmallFont());
	SetFrame(40, 10, 0, 0, 1, 1);
	InitFrame();
	StringBuilderCentered("14:47:05", 0);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(minx == 4 && maxx == 34 && miny == 2 && maxy == 6);

	/* Второй строки в компактном режиме нет */
	InitFrame();
	StringBuilderCentered("14:47:05", 1);
	extent(&minx, &maxx, &miny, &maxy);
	CHECK(maxx == -1);

	SetSmallFont(0);
	CHECK(!IsSmallFont());
}
