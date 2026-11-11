#ifndef HEX_CODEC_H
#define HEX_CODEC_H

#include <stddef.h>
#include <stdint.h>

/* Преобразует hex-символ в 0..15. Возвращает -1 для не-hex. */
int hex_char_to_int(char c);

/* Парсит hex-строку ровно из expected_len символов (expected_len чётное).
 * Строка должна быть null-terminated ровно на позиции expected_len
 * (длиннее/короче — ошибка).
 * out: буфер на expected_len/2 байт.
 * Возвращает 0 при успехе, -1 при ошибке. */
int hex_to_bytes(const char *hex, size_t expected_len, uint8_t *out);

/* Форматирует n байт в UPPERCASE hex-строку (2*n символов + '\0').
 * Возвращает malloc'd строку; освобождает вызывающий. NULL при ошибке/OOM. */
char *bytes_to_hex(const uint8_t *bytes, size_t n);

#endif /* HEX_CODEC_H */