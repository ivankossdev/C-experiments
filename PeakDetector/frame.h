#ifndef FRAME_H
#define FRAME_H

/*
 * Отрисовка кадра взята из ConsoleDisplay/showtime:
 * глобальный ASCII-буфер, рамка из '#', абсолютное позиционирование
 * каждой строки при выводе. Здесь размеры фиксированы, без зума.
 */
#define FRAME_MAX_W 96
#define FRAME_MAX_H 30
#define FRAME_MIN_W 60
#define FRAME_MIN_H 18

/* Буфер: FRAME_MAX_W видимых столбцов + один под '\0' в каждом ряду. */
extern char pic[FRAME_MAX_H][FRAME_MAX_W + 1];

/* Геометрия кадра: размер и положение в окне терминала. */
void SetFrame(int w, int h, int left, int top);

int FrameW(void);
int FrameH(void);
int FrameLeft(void);
int FrameTop(void);

/* Очищает буфер, рисует рамку текущего кадра. */
void InitFrame(void);

/* Выводит строки кадра через абсолютное позиционирование курсора. */
void DrawObj(void);

/* Запись в буфер с обрезкой по внутренней области кадра (рамка не рвётся). */
void FramePut(int x, int y, char ch);
void FramePrint(int x, int y, const char *text);

#endif /* FRAME_H */
