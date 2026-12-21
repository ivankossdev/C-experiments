#include "frame.h"

#include <stdio.h>
#include <string.h>

char pic[FRAME_MAX_H][FRAME_MAX_W + 1] = {0};

static int frame_w = FRAME_MIN_W;
static int frame_h = FRAME_MIN_H;
static int frame_left;
static int frame_top;

int FrameW(void) {
    return frame_w;
}

int FrameH(void) {
    return frame_h;
}

int FrameLeft(void) {
    return frame_left;
}

int FrameTop(void) {
    return frame_top;
}

void SetFrame(int w, int h, int left, int top) {
    if (w < 3) {
        w = 3;
    }
    if (h < 3) {
        h = 3;
    }
    if (w > FRAME_MAX_W) {
        w = FRAME_MAX_W;
    }
    if (h > FRAME_MAX_H) {
        h = FRAME_MAX_H;
    }

    frame_w = w;
    frame_h = h;
    frame_left = left < 0 ? 0 : left;
    frame_top = top < 0 ? 0 : top;
}

void InitFrame(void) {
    int x;
    int y;

    for (y = 0; y < FRAME_MAX_H; y++) {
        memset(pic[y], ' ', FRAME_MAX_W);
        pic[y][FRAME_MAX_W] = '\0';
    }

    for (x = 0; x < frame_w; x++) {
        pic[0][x] = '#';
        pic[frame_h - 1][x] = '#';
    }
    for (y = 0; y < frame_h; y++) {
        pic[y][0] = '#';
        pic[y][frame_w - 1] = '#';
    }
}

void DrawObj(void) {
    int y;

    /* Как в showtime: каждая строка ставится в свою позицию, поэтому кадр
       можно центрировать и он не прокручивает терминал. */
    for (y = 0; y < frame_h; y++) {
        printf("\033[%d;%dH", frame_top + y + 1, frame_left + 1);
        fwrite(pic[y], 1, (size_t) frame_w, stdout);
    }
}

void FramePut(int x, int y, char ch) {
    if (y <= 0 || y >= frame_h - 1) {
        return;
    }
    if (x <= 0 || x >= frame_w - 1) {
        return;
    }
    pic[y][x] = ch;
}

void FramePrint(int x, int y, const char *text) {
    size_t i;

    if (text == NULL) {
        return;
    }
    if (y <= 0 || y >= frame_h - 1) {
        return;
    }

    for (i = 0; text[i] != '\0'; i++) {
        int px = x + (int) i;

        if (px <= 0 || px >= frame_w - 1) {
            /* Текст начинается за пределами кадра или уже обрезан справа. */
            if (px >= frame_w - 1) {
                break;
            }
            continue;
        }
        pic[y][px] = text[i];
    }
}
