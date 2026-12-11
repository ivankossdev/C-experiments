#ifndef DRAW_H
#define DRAW_H

/* Базовый кадр (масштаб 1); на больших терминалах глифы рисуются 2×. */
#define BASE_W 100
#define BASE_H 26
#define MAX_SCALE 2

/* Буфер рассчитан на максимальный масштаб: 200×52. */
#define PIC_W (BASE_W * MAX_SCALE)
#define PIC_H (BASE_H * MAX_SCALE)

/* Текстовых строк максимум три: дата, время, день недели. */
#define TEXT_ROWS_MAX 3

/* Внутренняя область — всё, что не рамка. */
#define INTERIOR_LEFT 1
#define INTERIOR_TOP 1

/* Геометрия кадра: размер, положение в окне, масштаб глифов, число строк. */
void SetFrame(int w, int h, int left, int top, int scale, int text_rows);

int FrameW(void);
int FrameH(void);
int FrameLeft(void);
int FrameTop(void);
int FrameScale(void);
int FrameTextRows(void);

void InitFrame(void);
void DrawObj(void);

/* Буфер: PIC_W видимых столбцов + один под '\0' в каждом ряду. */
extern char pic[PIC_H][PIC_W + 1];

#endif /* DRAW_H */
