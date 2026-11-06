#include <string.h>
#include "simvol_handler.h"
#include "draw.h"
#include "font.h"

/* Геометрия символа в пикселях кадра */
#define GLYPH_W         5   /* ширина глифа */
#define GLYPH_H_DATA    8   /* строк в массиве глифа (последняя 0x00) */
#define GLYPH_BITS      5   /* значимых бит в строке глифа */
#define GLYPH_X_OFFSET  2   /* левый отступ внутри клетки символа */
#define CELL_W          6   /* шаг по X между символами (5 глиф + 1 зазор) */

/* Раскладка текстовых строк: верхний пиксель каждой из трёх строк.
   Учитывает рамку pic (строки 0 и yR-1) и 1 пустую строку-разделитель. */
#define TEXT_ROWS       3
static const int ROW_BASE_Y[TEXT_ROWS] = { 1, 9, 17 };

void AddSimvol(const int *s, int col, int row){
    int gx, gy, x0, y0, shift;

    if (s == NULL) return;
    if (row < 0 || row >= TEXT_ROWS) return;

    x0    = col * CELL_W + GLYPH_X_OFFSET;
    y0    = ROW_BASE_Y[row];
    shift = GLYPH_BITS - 1;

    for (gy = 0; gy < GLYPH_H_DATA; gy++) {
        for (gx = 0; gx < GLYPH_W; gx++) {
            int bit = (s[gy] >> (shift - gx)) & 0x01;
            pic[y0 + gy][x0 + gx] = bit ? '@' : ' ';
        }
    }
}

void SetSimvolPosition(char num, int col, int row){
    const int *bits = FontGet(num);
    if (bits != NULL) {
        AddSimvol(bits, col, row);
    }
}

void StringBuilder(char *str, int col, int row){
    int i, len = (int)strlen(str);
    for (i = 0; i < len; i++) {
        SetSimvolPosition(str[i], col + i, row);
    }
}