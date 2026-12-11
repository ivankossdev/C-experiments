#ifndef DRAW_H
#define DRAW_H

#define xR 100 /* максимальная ширина кадра в столбцах */
#define yR 26  /* максимальная высота кадра в строках */

/* Минимальный кадр, в который влезают все три строки:
   дата из 10 символов — 10*6-1 = 59 px, по одному пробелу от рамок
   и сами рамки → 63 столбца; три строки по 7 px + рамки → 23 строки. */
#define FRAME_MIN_W (2 + 2 + (10 * 6 - 1))
#define FRAME_MIN_H (2 + 3 * 7)

/* Внутренняя область — всё, что не рамка. Размеры кадра задаются
   SetFrameSize() и могут быть меньше xR×yR (под текущее окно). */
#define INTERIOR_LEFT 1
#define INTERIOR_TOP 1

void SetFrameSize(int w, int h);
int FrameW(void);
int FrameH(void);

void InitFrame(void);
void DrawObj(void);

/* Буфер: xR видимых столбцов + один под '\0' в каждом ряду. */
extern char pic[yR][xR + 1];

#endif /* DRAW_H */
