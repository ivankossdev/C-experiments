#include "tests.h"

#include "draw.h"
#include "font.h"
#include "simvol_handler.h"

static int ink_count(void) {
	int x, y, n = 0;

	for (y = 0; y < PIC_H; y++) {
		for (x = 0; x < PIC_W; x++) {
			if (pic[y][x] == '@') {
				n++;
			}
		}
	}
	return n;
}

void test_frame(void) {
	int x, y;

	/* 100×26: рамка, терминаторы, пустая внутренность */
	SetFrame(100, 26, 0, 0, 1, 3);
	InitFrame();
	CHECK(FrameW() == 100 && FrameH() == 26);
	CHECK(FrameScale() == 1 && FrameTextRows() == 3);
	for (y = 0; y < PIC_H; y++) {
		CHECK(pic[y][PIC_W] == '\0');
	}
	for (x = 0; x < 100; x++) {
		CHECK(pic[0][x] == '#' && pic[25][x] == '#');
	}
	for (y = 0; y < 26; y++) {
		CHECK(pic[y][0] == '#' && pic[y][99] == '#');
	}
	CHECK(pic[10][10] == ' ');

	/* Зажим размеров и масштаба */
	SetFrame(1000, 1000, 0, 0, 1, 3);
	CHECK(FrameW() == 100 && FrameH() == 26);
	SetFrame(1, 1, 0, 0, 1, 3);
	CHECK(FrameW() == 3 && FrameH() == 3);
	SetFrame(300, 80, 0, 0, 3, 3);
	CHECK(FrameScale() == MAX_SCALE);
	CHECK(FrameW() == 200 && FrameH() == 52);

	/* Глиф на границе внутренней области */
	SetFrame(100, 26, 0, 0, 1, 3);
	InitFrame();
	AddSimvol(FontGet('8'), 15, 2);
	CHECK(ink_count() > 0);
	InitFrame();
	AddSimvol(FontGet('8'), 16, 2);
	CHECK(ink_count() == 0);
	AddSimvol(FontGet('8'), 0, 3);
	AddSimvol(FontGet('8'), 0, -1);
	AddSimvol(FontGet('8'), -1, 0);
	CHECK(ink_count() == 0);

	/* Компактный кадр 63×23: col 9 влезает, col 10 — уже нет */
	SetFrame(63, 23, 0, 0, 1, 3);
	InitFrame();
	AddSimvol(FontGet('8'), 9, 2);
	CHECK(ink_count() > 0);
	InitFrame();
	AddSimvol(FontGet('8'), 10, 2);
	CHECK(ink_count() == 0);

	/* Зум 2×: каждый пиксель глифа — блок 2×2 */
	SetFrame(100, 26, 0, 0, 1, 3);
	InitFrame();
	AddSimvol(FontGet('8'), 0, 0);
	{
		int base = ink_count();

		CHECK(base > 0);
		SetFrame(200, 52, 0, 0, 2, 3);
		InitFrame();
		AddSimvol(FontGet('8'), 0, 0);
		CHECK(ink_count() == base * 4);
	}

	/* Позиция кадра в окне хранится отдельно от буфера */
	SetFrame(100, 26, 10, 7, 1, 3);
	CHECK(FrameLeft() == 10 && FrameTop() == 7);
	InitFrame();
	CHECK(pic[0][0] == '#' && pic[25][99] == '#');

	/* Компактный 3×5: глиф '8' целиком в кадре 35×7 */
	SetSmallFont(1);
	SetFrame(35, 7, 0, 0, 1, 1);
	InitFrame();
	AddSimvol(FontGetSmall('8'), 0, 0);
	CHECK(ink_count() == 13);
	SetSmallFont(0);
}
