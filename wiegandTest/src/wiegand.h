#ifndef WIEGAND_H
#define WIEGAND_H

#include <stdint.h>

/* Полная карта: 12 байт (8 заголовок + 4 payload) = 24 hex-символа. */
#define WIEGAND_CARD_BYTES       12
#define WIEGAND_CARD_HEX_LEN     (WIEGAND_CARD_BYTES * 2)   /* 24 */
#define WIEGAND_PAYLOAD_OFFSET   8
#define WIEGAND_PAYLOAD_BYTES    4

/* Компактный код: 2 hex facility + 4 hex card = 6 символов. */
#define WIEGAND_COMPACT_HEX_LEN  6

/* Первый байт заголовка: 0x1A = 26 (число значащих бит Wiegand-кадра). */
#define WIEGAND_HEADER_BYTE0     0x1A

/* Битовые поля payload (0..31, MSB-first внутри байта). */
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
    WIEGAND_ERR_INVALID_ARG = -1,   /* NULL / невалидный enum */
    WIEGAND_ERR_INVALID_HEX = -2,   /* не hex, неверная длина */
    WIEGAND_ERR_HEADER      = -3,   /* байт 0 / filler */
    WIEGAND_ERR_PARITY      = -4,   /* P0 / P1 */
    WIEGAND_ERR_OOM         = -5,   /* malloc / realloc */
    WIEGAND_ERR_IO          = -6    /* fopen / fread / ferror */
} WiegandStatus;

typedef enum {
    WIEGAND_FIELD_FACILITY,
    WIEGAND_FIELD_CARD
} WiegandField;

/* Предикаты: 0 = OK, -1 = fail. NULL-безопасны. */
int wiegand_validate_header(const uint8_t *card);
int wiegand_validate_parity(const uint8_t *card);

/* Композит: возвращает WIEGAND_OK, WIEGAND_ERR_HEADER,
 * WIEGAND_ERR_PARITY или WIEGAND_ERR_INVALID_ARG. */
WiegandStatus wiegand_validate_frame(const uint8_t *card);

/* Извлекает поле. 0 = успех, -1 = NULL/невалидный field. */
int wiegand_extract_field(const uint8_t *card, WiegandField field, int *out_value);

/* Кодирует (facility, card) в 12 байт. 0 = успех, -1 = диапазон/NULL. */
int wiegand_encode_fields(int facility, int card, uint8_t *out);

/* full 24-hex -> compact 6-hex. Возвращает WiegandStatus. */
WiegandStatus wiegand_full_to_compact(const char *full_hex, char *out);

/* compact 6-hex -> full 24-hex (UPPERCASE). Возвращает WiegandStatus. */
WiegandStatus wiegand_compact_to_full(const char *compact_hex, char *out);

/* Дамп n байт в '0'/'1' (MSB-first). malloc'd, caller frees. */
char *wiegand_to_bits(const uint8_t *bytes, int n_bytes);

#endif /* WIEGAND_H */