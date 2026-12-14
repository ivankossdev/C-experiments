#ifndef SIMVOL_HANDLER_H
#define SIMVOL_HANDLER_H

#include <stdint.h>

/* Метрики глифа в клетках (не зависят от масштаба). */
int CellWidth(void);
int GlyphHeight(void);
int SmallCellWidth(void);
int SmallGlyphHeight(void);

/* Выбор компактного шрифта 3×5 (для маленьких окон) и его признак. */
void SetSmallFont(int small);
int IsSmallFont(void);

void AddSimvol(const uint8_t *s, int col, int row);
void SetSimvolPosition(char num, int col, int row);
void StringBuilder(const char *str, int col, int row);

/* Рисует str по центру строки `row`. Если строка длиннее, чем влезает
   в кадр, — не рисует ничего (никаких обрезанных надписей). */
void StringBuilderCentered(const char *str, int row);

#endif /* SIMVOL_HANDLER_H */
