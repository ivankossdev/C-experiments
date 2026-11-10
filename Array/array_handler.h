#ifndef ARRAY_HANDLER_H
#define ARRAY_HANDLER_H

#define xR 100 /* Ширина кадра в столбцах (видимых) */
#define yR 29  /* Высота кадра в строках (видимых) */

/* Буфер: xR видимых столбцов + один под '\0' в каждом ряду.
   После InitFrame во всех рядах pic[y][xR] == '\0'. */
extern char pic[yR][xR + 1];

void InitFrame(int height, int width);
void Filling(int height, int width, char simv, int row);
void PrintObj(void);

#endif /* ARRAY_HANDLER_H */