#ifndef SIMVOL_HANDLER_H
#define SIMVOL_HANDLER_H

/* Метрики глифа в клетках (не зависят от масштаба). */
int CellWidth(void);
int GlyphHeight(void);

void AddSimvol(const int *s, int col, int row);
void SetSimvolPosition(char num, int col, int row);
void StringBuilder(const char *str, int col, int row);

/* Рисует str по центру строки `row`. Если строка длиннее, чем влезает
   в кадр, — не рисует ничего (никаких обрезанных надписей). */
void StringBuilderCentered(const char *str, int row);

#endif /* SIMVOL_HANDLER_H */
