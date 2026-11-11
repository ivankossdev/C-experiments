#ifndef CONV_H
#define CONV_H

/* Размер массива int, в который разбирается hex-строка: 12 байт. */
#define LEN_HEX_ARRAY   12

/* Длина hex-строки, соответствующей 12 байтам: 24 символа. */
#define HEX_STRING_LEN  (LEN_HEX_ARRAY * 2)

/* Количество бит в одном байте. */
#define LEN_BYTE        8

/* Смещение payload в массиве из 12 int: первые 8 байт — заголовок карты. */
#define PAYLOAD_OFFSET  8

/* Количество байт payload: 32 бита = 6 filler + P0 + facility(8) + card(16) + P1. */
#define PAYLOAD_BYTES   4

/* Границы битовых полей Wiegand 26-bit в payload (0..31):
 *   биты 0..5   — заполнитель (6 бит);
 *   бит 6       — P0, even parity (покрывает биты 7..18);
 *   биты 7..14  — FACILITY_CODE (8 бит);
 *   биты 15..30 — CARD_NUMBER   (16 бит);
 *   бит 31      — P1, odd parity (покрывает биты 19..30). */
#define WIEGAND_BIT_START     7
#define WIEGAND_FACILITY_END  14
#define WIEGAND_CARD_START    15
#define WIEGAND_BIT_END       31

/* Разрядность полей Wiegand. */
#define FACILITY_BITS   8
#define CARD_BITS       16

/* Parity-биты 26-bit Wiegand и покрываемые ими диапазоны:
 *   P0 (even) — бит 6 payload, покрывает биты 7..18 (facility + C0..C3);
 *   P1 (odd)  — бит 31 payload, покрывает биты 19..30 (C4..C15). */
#define WIEGAND_PARITY_P0_BIT    6
#define WIEGAND_PARITY_P0_END    18
#define WIEGAND_PARITY_P1_BIT    31
#define WIEGAND_PARITY_P1_START  19
#define WIEGAND_PARITY_P1_END    30

/* Длина "компактного" кода: 2 hex (facility) + 4 hex (card) = 6 символов. */
#define COMPACT_CODE_LEN  6

/* Первый байт заголовка полного кода карты.
 * 0x1A == 26 — число значащих бит в Wiegand-кадре. */
#define CARD_HEADER_BYTE0 0x1A

// 1A0000000000000002363647 -> 1B1B23
// 00011010 00000000 00000000 00000000 00000000 00000000 00000000 00000000  000000 1 | 00011011  0001 | 1011 00100011 | 1
// 00011010 00000000 00000000 00000000 00000000 00000000 00000000 00000000  000000 1 | 00011011  0001101100100011 | 1

// 1A00000000000000005295B2 -> 294AD9
// 00011010 00000000 00000000 00000000 00000000 00000000 00000000 00000000  000000 0 | 00101001  0100 | 1010 11011001 | 0
// 00011010 00000000 00000000 00000000 00000000 00000000 00000000 00000000  000000 0 | 00101001  0100101011011001 | 0

typedef enum {
    FACILITY_CODE,
    CARD_NUMBER
} CardData;

int  hexCharToInt(char c);
int *hexToIntArray(const char *data);                                    /* NULL при ошибке/OOM */
char *IntToBin(const int *data);                                         /* NULL при ошибке/OOM */
void print12ByteString(const char *data);
int  transformation(const char *inputData);                              /* 0 = успех, -1 = ошибка */
int  getCardData(const int *data, CardData card, int *out_value);        /* 0 = успех, -1 = ошибка */
int  validate_wiegand_parity(const int *data);                           /* 0 = OK, -1 = ошибка parity */

/* --- Обратная конвертация: compact -> full --- */
char *intArrayToHex(const int *data);                                    /* NULL при ошибке/OOM */
int  *buildCardIntArray(int facility, int card);                         /* NULL при ошибке/OOM */
char *compactToFullHex(const char *compact);                             /* NULL при ошибке/OOM */
int   reverse_transformation(const char *compactCode);                   /* 0 = успех, -1 = ошибка */

#endif /* CONV_H */