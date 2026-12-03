#ifndef CARD_FILE_H
#define CARD_FILE_H

#include <stddef.h>
#include <stdio.h>
#include "wiegand.h"

/* Memory ownership convention — см. hex_codec.h. */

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
 * но явно и одинаково для всех вызывающих. */
void card_list_init(CardList *list);

/* Флаги загрузчика (можно комбинировать через |).
 *
 * CARD_FILE_NONE (0) — по умолчанию: принимаются любые лексемы, дающие
 *   валидный hex-код правильной длины. parity/header НЕ проверяются:
 *   полный кадр с битым header/parity попадёт в CardList и будет отвергнут
 *   только на этапе анализа (card_report_full / wiegand_validate_frame).
 *   Это удобно, например, для демонстрации причин reject.
 *
 * CARD_FILE_VALIDATE_PARITY — строгий режим: после нормализации каждой
 *   записи вызывается wiegand_validate_frame; кадры с битым header или
 *   parity пишутся в stderr как «skipped (strict mode)» и в CardList
 *   не попадают.
 *
 * CARD_FILE_DEDUP — дедупликация: если нормализованный full-код уже
 *   присутствует в CardList (независимо от исходного представления —
 *   compact или full, любого регистра), запись пропускается с
 *   предупреждением в stderr («skipped (dedup)»). В списке остаётся
 *   первое вхождение с его исходным line_no. */
typedef enum {
    CARD_FILE_NONE            = 0,
    CARD_FILE_VALIDATE_PARITY = 1 << 0,
    CARD_FILE_DEDUP           = 1 << 1
} CardFileFlags;

/* Читает поток: одна карта на строку, '#' — комментарий, пустые строки
 * игнорируются. Принимает 6-hex (compact → разворачивается) и 24-hex (full).
 * Full нормализуется к UPPERCASE. Битые строки — предупреждение в stderr
 * и skip.
 *
 * Контракт CardList: out должен быть инициализирован (card_list_init или
 * {0}). Повторный вызов на той же out безопасен — старое содержимое
 * освобождается («load» = «replace»).
 *
 * Возвращает:
 *   WIEGAND_OK              — успех (возможно 0 карт)
 *   WIEGAND_ERR_INVALID_ARG — NULL args
 *   WIEGAND_ERR_OOM         — malloc/realloc
 *   WIEGAND_ERR_IO          — ferror(stream) */
WiegandStatus card_file_load_stream(FILE *stream, const char *name,
                                    CardFileFlags flags, CardList *out);

/* Открывает path, вызывает card_file_load_stream.
 * Дополнительно возвращает WIEGAND_ERR_IO если fopen не удался.
 * «load» = «replace»: и при ошибке открытия старое содержимое out
 * освобождается, out остаётся пустым (items == NULL, count == capacity == 0). */
WiegandStatus card_file_load(const char *path, CardFileFlags flags, CardList *out);

/* Освобождает items и обнуляет структуру. NULL-безопасен. */
void card_list_free(CardList *list);

#endif /* CARD_FILE_H */