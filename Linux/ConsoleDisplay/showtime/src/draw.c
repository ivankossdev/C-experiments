#include <stdio.h>
#include "draw.h"

char pic[yR][xR + 1] = {0};

void DrawObj(void){
    int y;
    for (y = 0; y < yR; y++) {
        printf("%s\n", pic[y]);
    }
}

void InitFrame(int h, int w){
    int x, y;

    /* Зажимаем параметры по размеру буфера. */
    if (h > yR) h = yR;
    if (w > xR) w = xR;

    /* Слишком маленький кадр не имеет смысла — ничего не рисуем. */
    if (h < 3 || w < 3) return;

    /* Полная очистка буфера + терминаторы. */
    for (y = 0; y < yR; y++) {
        for (x = 0; x < xR; x++) {
            pic[y][x] = ' ';
        }
        pic[y][xR] = '\0';
    }

    /* Рамка. */
    for (x = 0; x < w; x++) {
        pic[0][x]     = '#';
        pic[h - 1][x] = '#';
    }
    for (y = 0; y < h; y++) {
        pic[y][0]     = '#';
        pic[y][w - 1] = '#';
    }
}