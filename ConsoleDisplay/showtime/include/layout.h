#ifndef LAYOUT_H
#define LAYOUT_H

/* Сколько символов в самой длинной строке для данного числа строк кадра. */
int LayoutWidestChars(int text_rows);

/* Минимальный кадр, в который влезают строки при данном масштабе. */
int LayoutMinWidth(int scale, int text_rows);
int LayoutMinHeight(int scale, int text_rows);

/*
 * Выбирает наибольший масштаб и максимальное число строк, которые влезают
 * в окно cols×rows. Возвращает 1 при успехе; иначе 0, а значения
 * *scale и *text_rows не меняются.
 */
int LayoutPick(int cols, int rows, int *scale, int *text_rows);

#endif /* LAYOUT_H */
