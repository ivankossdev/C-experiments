#ifndef SIMVOL_HANDLER_H
#define SIMVOL_HANDLER_H

#include <stdbool.h>

void AddSimvol(const int *s, int col, int row);
void SetSimvolPosition(char c, int col, int row);
void StringBuilder(const char *str, int col, int row);

/*
 * Эффект печатной машинки: посимвольно рисует str, автоматически перенося
 * на 3 строки по TEXT_COLS_PER_ROW символов. Если freeze == true — пауза
 * 50 мс между символами.
 */
void StringBuilderTypewriter(const char *str, bool freeze);

#endif /* SIMVOL_HANDLER_H */