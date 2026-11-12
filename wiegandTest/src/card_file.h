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

/* Обязательный первый шаг. Эквивалент `CardList list = {0};`,
 * но явно и одинаково для всех вызывающих.
 *
 * Контракт CardList: перед первым использованием структура должна быть
 * инициализирована (card_list_init или {0}). card_file_load* заменяет
 * содержимое — старое освобождается. После работы — card_list_free. */
void card_list_init(CardList *list);

/* Читает поток: одна карта на строку, '#' — комментарий, пустые строки
 * игнорируются. Принимает 6-hex (compact → разворачивается) и 24-hex (full).
 * Full нормализуется к UPPERCASE. Битые строки — предупреждение в stderr
 * и skip.
 *
 * Возвращает:
 *   WIEGAND_OK              — успех (возможно 0 карт)
 *   WIEGAND_ERR_INVALID_ARG — NULL args
 *   WIEGAND_ERR_OOM         — malloc/realloc
 *   WIEGAND_ERR_IO          — ferror(stream) */
WiegandStatus card_file_load_stream(FILE *stream, const char *name, CardList *out);

/* Открывает path, вызывает card_file_load_stream.
 * Дополнительно возвращает WIEGAND_ERR_IO если fopen не удался. */
WiegandStatus card_file_load(const char *path, CardList *out);

/* Освобождает items и обнуляет структуру. NULL-безопасен. */
void card_list_free(CardList *list);

#endif /* CARD_FILE_H */