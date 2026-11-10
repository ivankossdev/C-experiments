#ifndef DRAW_H
#define DRAW_H

#define xR 100 /* видимая ширина кадра в столбцах */
#define yR 29  /* видимая высота кадра в строках */

/* Внутренняя область — всё, что не рамка. */
#define INTERIOR_LEFT 1
#define INTERIOR_TOP 1
#define INTERIOR_RIGHT (xR - 2)
#define INTERIOR_BOTTOM (yR - 2)

/* Буфер: xR видимых столбцов + один под '\0' в каждом ряду. */
extern char pic[yR][xR + 1];

void InitFrame(int height, int width);
void DrawObj(void);
void Filling(int height, int width, char simv, int row);
void SlowFilling(char simv);

#endif /* DRAW_H */