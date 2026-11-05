#ifndef CONV_H
#define CONV_H

#define LEN_HEX_ARRAY   12
#define LEN_BYTE        8
#define ADDRES          8
#define END_BYTES       4
#define HEX_STRING_LEN  (LEN_HEX_ARRAY * 2)   /* 24 hex-символа = 12 байт */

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
int *hexToIntArray(char *data);            /* NULL при ошибке валидации/OOM */
char *IntToBin(int *data);                 /* NULL при ошибке/OOM          */
void print12ByteString(char *data);
int  transformation(char *inputData);      /* 0 = успех, -1 = ошибка        */
int  getCardData(int *data, CardData card);

#endif /* CONV_H */