#ifndef TERMINAL_H
#define TERMINAL_H

#include <stdbool.h>

/* Проверяет, что stdout — терминал, и устанавливает обработчики сигналов.
   Возвращает false, если работать с терминалом нельзя. */
bool TerminalInit(void);

/* Очищает экран и скрывает курсор. */
void TerminalBegin(void);

/* Очищает экран, не меняя видимость курсора. */
void TerminalClear(void);

/* Показывает курсор, если он был скрыт. Безопасно вызывать повторно. */
void TerminalRestore(void);

#endif /* TERMINAL_H */
