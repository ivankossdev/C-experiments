#ifndef WIEGAND_H
#define WIEGAND_H

#include <stdint.h>

/* Memory ownership convention — см. hex_codec.h. */

/* Полная карта: 12 байт (8 заголовок + 4 payload) = 24 hex-символа. */
#define WIEGAND_CARD_BYTES       12
#define WIEGAND_CARD_HEX_LEN     (WIEGAND_CARD_BYTES * 2)   /* 24 */
#define WIEGAND_PAYLOAD_OFFSET   8
#define WIEGAND_PAYLOAD_BYTES    4

/* Компактный код: 2 hex facility + 4 hex card = 6 символов. */
#define WIEGAND_COMPACT_HEX_LEN  6

/* Первый байт заголовка: 0x1A = 26 (число значащих бит Wiegand-кадра). */
#define WIEGAND_HEADER_BYTE0     0x1A

#define WIEGAND_BIT_START        7
#define WIEGAND_FACILITY_END     14
#define WIEGAND_CARD_START       15
#define WIEGAND_BIT_END          31

#define WIEGAND_FACILITY_BITS    8
#define WIEGAND_CARD_BITS        16

#define WIEGAND_PARITY_P0_BIT    6
#define WIEGAND_PARITY_P0_END    18
#define WIEGAND_PARITY_P1_BIT    31
#define WIEGAND_PARITY_P1_START  19
#define WIEGAND_PARITY_P1_END    30

/* Коды возврата для составных операций.
 * Предикаты (validate_header, validate_parity, extract_field,
 * encode_fields) по-прежнему возвращают int (0 = успех, -1 = ошибка). */
typedef enum {
    WIEGAND_OK              =  0,
    WIEGAND_ERR_INVALID_ARG = -1,
    WIEGAND_ERR_INVALID_HEX = -2,
    WIEGAND_ERR_HEADER      = -3,
    WIEGAND_ERR_PARITY      = -4,
    WIEGAND_ERR_OOM         = -5,
    WIEGAND_ERR_IO          = -6
} WiegandStatus;

typedef enum {
    WIEGAND_FIELD_FACILITY,
    WIEGAND_FIELD_CARD
} WiegandField;

/* Предикаты: 0 = OK, -1 = fail. NULL-безопасны. */
int wiegand_validate_header(const uint8_t *card);
int wiegand_validate_parity(const uint8_t *card);

/* Композит. */
WiegandStatus wiegand_validate_frame(const uint8_t *card);

/* Извлекает поле. 0 = успех, -1 = NULL/невалидный field. */
int wiegand_extract_field(const uint8_t *card, WiegandField field, int *out_value);

/* Кодирует (facility, card) в 12 байт. 0 = успех, -1 = диапазон/NULL. */
int wiegand_encode_fields(int facility, int card, uint8_t *out);

/* full 24-hex -> compact 6-hex.
 * out: буфер минимум WIEGAND_COMPACT_HEX_LEN+1 (владелец — вызывающий). */
WiegandStatus wiegand_full_to_compact(const char *full_hex, char *out);

/* compact 6-hex -> full 24-hex (UPPERCASE).
 * out: буфер минимум WIEGAND_CARD_HEX_LEN+1 (владелец — вызывающий). */
WiegandStatus wiegand_compact_to_full(const char *compact_hex, char *out);

/* Дамп n_bytes байт в массив значений 0/1 (MSB-first, ровно n_bytes*8
 * элементов; это не символы '0'/'1', а байты со значением 0 или 1).
 * out: caller-buffer размером n_bytes*8 (без '\0').
 * Возвращает WIEGAND_OK или WIEGAND_ERR_INVALID_ARG (NULL / n_bytes<=0). */
WiegandStatus wiegand_to_bits(const uint8_t *bytes, int n_bytes, char *out);

#endif /* WIEGAND_H */