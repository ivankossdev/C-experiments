#ifndef DRAW_H
#define DRAW_H

#define xR 100  /* видимая ширина кадра в столбцах */
#define yR 26   /* видимая высота кадра в строках */

/* Внутренняя область — всё, что не рамка.
   Рамка занимает столбцы/строки 0 и xR-1 / yR-1.
   Символы рисуются только в INTERIOR_*, не задевая рамку. */
#define INTERIOR_LEFT   1
#define INTERIOR_TOP    1
#define INTERIOR_RIGHT  (xR - 2)
#define INTERIOR_BOTTOM (yR - 2)

void InitFrame(int h, int w);
void DrawObj(void);

/* Буфер: xR видимых столбцов + один под '\0' в каждом ряду. */
extern char pic[yR][xR + 1];

#endif /* DRAW_H */