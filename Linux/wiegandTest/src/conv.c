#include "conv.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Безопасная длина строки: ищет '\0' только в первых (max_len + 1) байтах.
 * Возвращает длину или -1, если нуля в этом окне нет. */
static int bounded_strlen(const char *data, int max_len) {
    const char *end = memchr(data, '\0', (size_t)max_len + 1);
    if (end == NULL) {
        return -1;
    }
    return (int)(end - data);
}

/* Возвращает бит payload по позиции 0..31 (MSB-first внутри байта).
 * bitPosition=0 — старший бит первого байта payload (data[PAYLOAD_OFFSET]).
 * bitPosition=31 — младший бит последнего байта payload. */
static int payload_bit(const int *data, int bitPosition) {
    int byte_idx    = PAYLOAD_OFFSET + bitPosition / LEN_BYTE;
    int bit_in_byte = LEN_BYTE - 1 - (bitPosition % LEN_BYTE);
    return (data[byte_idx] >> bit_in_byte) & 0x01;
}

/* Преобразует символ char в int. Возвращает -1, если символ не hex. */
int hexCharToInt(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}

/* Преобразует hex-строку (ровно 24 символа, null-terminated) в массив из 12 int.
 * Возвращает NULL при невалидном входе или нехватке памяти. */
int *hexToIntArray(const char *data) {
    if (data == NULL) {
        return NULL;
    }
    if (bounded_strlen(data, HEX_STRING_LEN) != HEX_STRING_LEN) {
        return NULL;
    }

    /* Валидируем все символы до аллокации/сдвигов, чтобы исключить UB вида (-1) << 4. */
    for (int i = 0; i < HEX_STRING_LEN; i++) {
        if (hexCharToInt(data[i]) < 0) {
            return NULL;
        }
    }

    int *outData = calloc(LEN_HEX_ARRAY, sizeof(int));
    if (outData == NULL) {
        return NULL;
    }

    int arrayCount = 0;
    for (int i = 0; i < HEX_STRING_LEN; i++) {
        int v = hexCharToInt(data[i]);
        if (!(i % 2)) {
            outData[arrayCount] = v << 4;
        } else {
            outData[arrayCount] |= v;
            arrayCount++;
        }
    }
    return outData;
}

/* Преобразует 12-байтный массив int в массив битов (по одному char на бит).
 * Возвращает NULL при невалидном входе или нехватке памяти. */
char *IntToBin(const int *data) {
    if (data == NULL) {
        return NULL;
    }
    char *bits = calloc(LEN_BYTE * LEN_HEX_ARRAY, sizeof(char));
    if (bits == NULL) {
        return NULL;
    }
    for (int byte_idx = 0, bit_idx = 0; byte_idx < LEN_HEX_ARRAY; byte_idx++) {
        for (int bit = LEN_BYTE - 1; bit >= 0; bit--) {
            bits[bit_idx] = (data[byte_idx] >> bit) & 0x01;
            bit_idx++;
        }
    }
    return bits;
}

/* Печатает 12-байтную строку побитово с разделением по 8 бит */
void print12ByteString(const char *data) {
    if (data == NULL) {
        return;
    }
    for (int i = 0; i < LEN_HEX_ARRAY * LEN_BYTE; i++) {
        printf("%d", data[i]);
        if (i % 8 == 7) printf(" ");
    }
    printf("\n");
}

/* Проверяет parity-биты кадра Wiegand 26-bit:
 *   P0 (even parity, бит 6): P0 == XOR(bits[7..18]);
 *   P1 (odd  parity, бит 31): P1 == NOT XOR(bits[19..30]).
 * Возвращает 0 если обе корректны, -1 иначе (или при NULL). */
int validate_wiegand_parity(const int *data) {
    if (data == NULL) {
        return -1;
    }

    /* P0: even parity над bits 7..18. */
    int p0      = payload_bit(data, WIEGAND_PARITY_P0_BIT);
    int xor_p0  = 0;
    for (int b = WIEGAND_BIT_START; b <= WIEGAND_PARITY_P0_END; b++) {
        xor_p0 ^= payload_bit(data, b);
    }
    if (p0 != xor_p0) {
        return -1;
    }

    /* P1: odd parity над bits 19..30. */
    int p1     = payload_bit(data, WIEGAND_PARITY_P1_BIT);
    int xor_p1 = 0;
    for (int b = WIEGAND_PARITY_P1_START; b <= WIEGAND_PARITY_P1_END; b++) {
        xor_p1 ^= payload_bit(data, b);
    }
    if (p1 == xor_p1) {   /* odd: P1 должен быть противоположен XOR */
        return -1;
    }

    return 0;
}

/* Функция выводит в консоль данные номера карты и фасилити код.
 * Возвращает 0 при успехе, -1 при ошибке (в т.ч. при провале parity). */
int transformation(const char *inputData) {
    int *intArray = hexToIntArray(inputData);
    if (intArray == NULL) {
        fprintf(stderr, "transformation: invalid input data (\"%s\")\n",
                inputData != NULL ? inputData : "(null)");
        return -1;
    }

    char *toBin = IntToBin(intArray);
    if (toBin == NULL) {
        fprintf(stderr, "transformation: IntToBin failed\n");
        free(intArray);
        return -1;
    }

    /* "Сырые" данные печатаем всегда — полезно для отладки. */
    printf("Wiegand raw:");
    for (int i = 0; i < LEN_HEX_ARRAY; i++) {
        printf(" %02X", (unsigned)intArray[i]);
    }
    printf("\n");
    print12ByteString(toBin);

    /* Проверка parity: битый кадр отбраковываем. */
    if (validate_wiegand_parity(intArray) != 0) {
        fprintf(stderr, "transformation: Wiegand parity check failed, card rejected\n");
        free(toBin);
        free(intArray);
        return -1;
    }
    printf("PARITY        OK (P0=even, P1=odd)\n");

    int fCode = 0;
    int cNum  = 0;
    if (getCardData(intArray, FACILITY_CODE, &fCode) != 0 ||
        getCardData(intArray, CARD_NUMBER,   &cNum)  != 0) {
        fprintf(stderr, "transformation: getCardData failed\n");
        free(toBin);
        free(intArray);
        return -1;
    }

    printf("FACILITY_CODE DEC %d, HEX 0x%x\n", fCode, (unsigned)fCode);
    printf("CARD_NUMBER   DEC %d, HEX 0x%x\n", cNum,  (unsigned)cNum);
    printf("\n");

    free(toBin);
    free(intArray);
    return 0;
}

/* Извлекает FACILITY_CODE или CARD_NUMBER из payload.
 * Результат пишет в *out_value.
 * Возвращает 0 при успехе, -1 при ошибке (NULL-аргументы или неизвестный card). */
int getCardData(const int *data, CardData card, int *out_value) {
    if (data == NULL || out_value == NULL) {
        return -1;
    }

    int internalData = 0;
    int fCodeCnt = FACILITY_BITS - 1;
    int crdCnt   = CARD_BITS - 1;

    for (int byte_idx = 0, bitPosition = 0; byte_idx < PAYLOAD_BYTES; byte_idx++) {
        for (int bit = LEN_BYTE - 1; bit >= 0; bit--) {
            if (bitPosition >= WIEGAND_BIT_START && bitPosition < WIEGAND_BIT_END) {
                switch (card) {
                    case FACILITY_CODE:
                        if (bitPosition <= WIEGAND_FACILITY_END) {
                            internalData |= ((data[byte_idx + PAYLOAD_OFFSET] >> bit) & 0x01) << fCodeCnt;
                            fCodeCnt--;
                        }
                        break;
                    case CARD_NUMBER:
                        if (bitPosition >= WIEGAND_CARD_START) {
                            internalData |= ((data[byte_idx + PAYLOAD_OFFSET] >> bit) & 0x01) << crdCnt;
                            crdCnt--;
                        }
                        break;
                    default:
                        return -1;
                }
            }
            bitPosition++;
        }
    }

    *out_value = internalData;
    return 0;
}