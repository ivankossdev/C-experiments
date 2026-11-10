#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "draw.h"
#include "font.h"
#include "simvol_handler.h"

/* Геометрия символа */
#define GLYPH_W 5
#define GLYPH_H_DATA 8
#define GLYPH_BITS 5
#define GLYPH_X_OFFSET 2
#define CELL_W 6

/* Раскладка текста: 3 строки по 15 символов */
#define TEXT_COLS_PER_ROW 15
#define TEXT_ROWS 3
#define MAX_TEXT_CHARS (TEXT_COLS_PER_ROW * TEXT_ROWS)

/* Базовые Y каждой из трёх текстовых строк (совпадает с прошлой версией). */
static const int ROW_BASE_Y[TEXT_ROWS] = {1, 9, 17};

static void clear_screen(void) {
    fputs("\033[2J\033[H", stdout);
    fflush(stdout);
}

void AddSimvol(const int *s, int col, int row) {
    int gx, gy, x0, y0;

    if (s == NULL) return;
    if (col < 0 || row < 0 || row >= TEXT_ROWS) return;

    x0 = col * CELL_W + GLYPH_X_OFFSET;
    y0 = ROW_BASE_Y[row];

    /* Глиф должен уместиться во внутренней области целиком. */
    if (x0 < INTERIOR_LEFT) return;
    if (x0 + GLYPH_W - 1 > INTERIOR_RIGHT) return;
    if (y0 < INTERIOR_TOP) return;
    if (y0 + GLYPH_H_DATA - 1 > INTERIOR_BOTTOM) return;

    for (gy = 0; gy < GLYPH_H_DATA; gy++) {
        for (gx = 0; gx < GLYPH_W; gx++) {
            int bit = (s[gy] >> (GLYPH_BITS - 1 - gx)) & 0x01;
            pic[y0 + gy][x0 + gx] = bit ? '@' : ' ';
        }
    }
}

void SetSimvolPosition(char c, int col, int row) {
    const int *bits = FontGet(c);
    if (bits != NULL) {
        AddSimvol(bits, col, row);
    }
}

void StringBuilder(const char *str, int col, int row) {
    int i, len;

    if (str == NULL) return;

    len = (int)strlen(str);
    for (i = 0; i < len; i++) {
        SetSimvolPosition(str[i], col + i, row);
    }
}

void StringBuilderTypewriter(const char *str, bool freeze) {
    int i, len;

    if (str == NULL) return;

    len = (int)strlen(str);
    if (len > MAX_TEXT_CHARS) len = MAX_TEXT_CHARS;

    for (i = 0; i < len; i++) {
        int row = i / TEXT_COLS_PER_ROW;
        int col = i % TEXT_COLS_PER_ROW;

        SetSimvolPosition(str[i], col, row);
        DrawObj();
        if (freeze) usleep(50000);
        if (i < len - 1) clear_screen();
    }
}