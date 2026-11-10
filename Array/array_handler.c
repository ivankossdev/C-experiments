#include <stdio.h>

#include "array_handler.h"

char pic[yR][xR + 1] = {0};

void PrintObj(void) {
    int i;

    for (i = 0; i < yR; i++) {
        printf("%s\n", pic[i]);
    }
}

/*
 * Заливает внутренность кадра символом simv.
 *
 * row == 0  — залить всю внутренность (от строки 1 до height-2).
 * row >  0  — залить от строки 1 до строки row включительно.
 *
 * row зажимается по допустимому диапазону, чтобы не выйти за pic.
 */
void Filling(int height, int width, char simv, int row) {
    int x, y, y_end;

    if (height > yR) height = yR;
    if (width > xR) width = xR;
    if (height < 3 || width < 3) return;

    if (row <= 0) {
        y_end = height - 2; /* до нижней рамки не включительно */
    } else {
        if (row > height - 2) row = height - 2;
        y_end = row;
    }

    for (y = 1; y <= y_end; y++) {
        for (x = 1; x < width - 1; x++) {
            pic[y][x] = simv;
        }
    }
}

/*
 * Рисует рамку height × width и расставляет '\0' в конце каждой строки.
 * Параметры зажимаются по размеру буфера.
 */
void InitFrame(int height, int width) {
    int x, y;

    if (height > yR) height = yR;
    if (width > xR) width = xR;
    if (height < 3 || width < 3) return;

    for (y = 0; y < yR; y++) {
        for (x = 0; x < xR; x++) {
            if (y == 0 || y == height - 1 || x == 0 || x == width - 1) {
                pic[y][x] = '#';
            } else {
                pic[y][x] = ' ';
            }
        }
        pic[y][xR] = '\0';
    }
}