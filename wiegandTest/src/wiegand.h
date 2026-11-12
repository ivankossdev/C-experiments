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

/* Битовые поля payload (0..31, MSB-first внутри байта):
 *   0..5   filler;
 *   6      P0 (even parity над 7..18);
 *   7..14  FACILITY_CODE (8 бит);
 *   15..30 CARD_NUMBER   (16 бит);
 *   31     P1 (odd parity над 19..30). */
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

typedef enum {
    WIEGAND_FIELD_FACILITY,
    WIEGAND_FIELD_CARD
} WiegandField;

/* Проверяет заголовок: card[0]==WIEGAND_HEADER_BYTE0 и card[1..7]==0.
 * Возвращает 0 при успехе, -1 иначе (в т.ч. NULL). */
int wiegand_validate_header(const uint8_t *card);

/* Проверяет parity P0 (even) и P1 (odd) в payload.
 * Возвращает 0 при успехе, -1 иначе (в т.ч. NULL). */
int wiegand_validate_parity(const uint8_t *card);

/* Полная валидация кадра: заголовок + parity.
 * Возвращает 0 при успехе, -1 иначе (в т.ч. NULL). */
int wiegand_validate_frame(const uint8_t *card);

/* Извлекает поле из payload.
 * Возвращает 0 при успехе, -1 (NULL/невалидный field). */
int wiegand_extract_field(const uint8_t *card, WiegandField field, int *out_value);

/* Кодирует facility и card в 12-байтный буфер out (parity считается).
 * facility ∈ [0, 0xFF], card ∈ [0, 0xFFFF].
 * Возвращает 0 при успехе, -1 при ошибке. */
int wiegand_encode_fields(int facility, int card, uint8_t *out);

/* Полный 24-hex -> компактный 6-hex.
 * Валидирует весь кадр (заголовок + parity); при ошибке возвращает -1.
 * out: буфер минимум WIEGAND_COMPACT_HEX_LEN+1. */
int wiegand_full_to_compact(const char *full_hex, char *out);

/* Компактный 6-hex -> полный 24-hex (UPPERCASE).
 * out: буфер минимум WIEGAND_CARD_HEX_LEN+1. */
int wiegand_compact_to_full(const char *compact_hex, char *out);

/* Дамп n байт в массив '0'/'1' (MSB-first, n*8 символов).
 * Возвращает malloc'd массив; освобождает вызывающий. NULL при ошибке/OOM. */
char *wiegand_to_bits(const uint8_t *bytes, int n_bytes);

#endif /* WIEGAND_H */