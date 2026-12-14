#ifndef LAYOUT_H
#define LAYOUT_H

/* Сколько символов в самой длинной строке для данного числа строк кадра. */
int LayoutWidestChars(int text_rows);

/* Минимальный кадр, в который влезают строки при данном масштабе/шрифте. */
int LayoutMinWidth(int scale, int text_rows, int small);
int LayoutMinHeight(int scale, int text_rows, int small);

/*
 * Выбирает наибольший масштаб и максимальное число строк, которые влезают
 * в окно cols×rows; если не влезает и крупный шрифт, пробует компактный
 * 3×5 (только время). Возвращает 1 при успехе; иначе 0, а значения
 * *scale, *text_rows и *small не меняются.
 */
int LayoutPick(int cols, int rows, int *scale, int *text_rows, int *small);

#endif /* LAYOUT_H */
