#include <stdio.h>
#include <unistd.h>

#include "draw.h"

char pic[yR][xR + 1] = {0};

static void clear_screen(void) {
    fputs("\033[2J\033[H", stdout);
    fflush(stdout);
}

void DrawObj(void) {
    int y;
    for (y = 0; y < yR; y++) {
        printf("%s\n", pic[y]);
    }
}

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

/*
 * Заливает внутренность кадра символом simv.
 * row <= 0  — залить всю внутренность (до INTERIOR_BOTTOM).
 * row >  0  — залить от верха до строки row включительно.
 */
void Filling(int height, int width, char simv, int row) {
    int x, y, y_end;

    if (height > yR) height = yR;
    if (width > xR) width = xR;
    if (height < 3 || width < 3) return;

    if (row <= 0) {
        y_end = height - 2;
    } else {
        y_end = (row > height - 2) ? (height - 2) : row;
    }

    for (y = 1; y <= y_end; y++) {
        for (x = 1; x < width - 1; x++) {
            pic[y][x] = simv;
        }
    }
}

/*
 * Постепенно заливает внутренность символом simv: строка за строкой,
 * 100 мс на строку. Нижняя рамка не затрагивается.
 */
void SlowFilling(char simv) {
    int row;

    clear_screen();
    for (row = 1; row <= yR - 2; row++) {
        Filling(yR, xR, simv, row);
        DrawObj();
        usleep(100000);
        clear_screen();
    }
}