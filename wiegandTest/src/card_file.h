#ifndef CARD_FILE_H
#define CARD_FILE_H

#include <stddef.h>
#include <stdio.h>
#include "wiegand.h"

typedef struct {
    char code[WIEGAND_CARD_HEX_LEN + 1];  /* нормализованный full, UPPERCASE */
    int  line_no;                         /* исходная строка — для диагностики */
} CardEntry;

typedef struct {
    CardEntry *items;
    size_t     count;
    size_t     capacity;
} CardList;

/* Читает поток: одна карта на строку, '#' — комментарий, пустые строки
 * игнорируются. Принимает 6-hex (compact → разворачивается) и 24-hex (full).
 * Full нормализуется к UPPERCASE.
 * Битые строки — предупреждение в stderr и skip.
 * name используется только в сообщениях об ошибках.
 * Возвращает 0 при успехе (даже если 0 карт), -1 при OOM/ошибке чтения. */
int card_file_load_stream(FILE *stream, const char *name, CardList *out);

/* Открывает path и вызывает card_file_load_stream. */
int card_file_load(const char *path, CardList *out);

/* Освобождает list->items и обнуляет структуру. Безопасно на NULL. */
void card_list_free(CardList *list);

#endif /* CARD_FILE_H */