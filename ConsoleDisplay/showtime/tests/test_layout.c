#include "tests.h"

#include "layout.h"

static void check_pick(int cols, int rows, int want_scale, int want_rows, int want_small) {
	int scale = 0;
	int text_rows = 0;
	int small = 0;
	int ok = LayoutPick(cols, rows, &scale, &text_rows, &small);

	if (want_scale == 0) {
		CHECK(!ok);
		return;
	}

	CHECK(ok);
	CHECK(scale == want_scale);
	CHECK(text_rows == want_rows);
	CHECK(small == want_small);
}

void test_layout(void) {
	CHECK(LayoutWidestChars(3) == 10);
	CHECK(LayoutWidestChars(2) == 9);
	CHECK(LayoutWidestChars(1) == 8);

	CHECK(LayoutMinWidth(1, 3, 0) == 63);
	CHECK(LayoutMinHeight(1, 3, 0) == 23);
	CHECK(LayoutMinWidth(1, 2, 0) == 57);
	CHECK(LayoutMinHeight(1, 2, 0) == 16);
	CHECK(LayoutMinWidth(1, 1, 0) == 51);
	CHECK(LayoutMinHeight(1, 1, 0) == 9);
	CHECK(LayoutMinWidth(2, 3, 0) == 122);
	CHECK(LayoutMinHeight(2, 3, 0) == 44);
	CHECK(LayoutMinWidth(1, 1, 1) == 35);
	CHECK(LayoutMinHeight(1, 1, 1) == 7);

	/* 2× — только полная раскладка и только если влезает целиком */
	check_pick(200, 60, 2, 3, 0);
	check_pick(122, 44, 2, 3, 0);
	check_pick(200, 30, 1, 3, 0);
	check_pick(121, 44, 1, 3, 0);
	check_pick(130, 30, 1, 3, 0);

	/* Обычные окна: 3 строки, затем компактные режимы */
	check_pick(100, 26, 1, 3, 0);
	check_pick(80, 24, 1, 3, 0);
	check_pick(63, 23, 1, 3, 0);
	check_pick(62, 23, 1, 2, 0);
	check_pick(60, 25, 1, 2, 0);
	check_pick(57, 16, 1, 2, 0);
	check_pick(56, 16, 1, 1, 0);
	check_pick(55, 25, 1, 1, 0);
	check_pick(51, 9, 1, 1, 0);

	/* Совсем маленькие окна — компактный 3×5, только время */
	check_pick(50, 15, 1, 1, 1);
	check_pick(50, 9, 1, 1, 1);
	check_pick(40, 10, 1, 1, 1);
	check_pick(35, 7, 1, 1, 1);

	/* Меньше минимума — не влезает ничего */
	check_pick(34, 7, 0, 0, 0);
	check_pick(35, 6, 0, 0, 0);
}
