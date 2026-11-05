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

/* Количество байт payload: 32 бита = facility(8) + card(16) + служебные(8). */
#define PAYLOAD_BYTES   4

/* Границы битовых полей Wiegand в payload (0..31):
 *   биты 0..6   — служебные/чётность (7 бит);
 *   биты 7..14  — FACILITY_CODE (8 бит);
 *   биты 15..30 — CARD_NUMBER   (16 бит);
 *   бит 31      — служебный/чётность (1 бит). */
#define WIEGAND_BIT_START     7
#define WIEGAND_FACILITY_END  14
#define WIEGAND_CARD_START    15
#define WIEGAND_BIT_END       31

/* Разрядность полей Wiegand. */
#define FACILITY_BITS   8
#define CARD_BITS       16

// 1A0000000000000002363647 -> 1B1B23                                         1 - не четное к-во бит| четное к-во бит 1
// 00011010 00000000 00000000 00000000 00000000 00000000 00000000 00000000  000000 1 | 00011011  0001 | 1011 00100011 | 1
// 00011010 00000000 00000000 00000000 00000000 00000000 00000000 00000000  000000 1 | 00011011  0001101100100011 | 1

// 1A00000000000000005295B2 -> 294AD9                                         0 - четное к-во бит   | не четное к-во бит 0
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

#endif /* CONV_H */