#include <stdio.h>
#include <stdlib.h>
#include "conv.h"

static int checks_run    = 0;
static int checks_failed = 0;

/* Универсальная проверка: работает и в release-сборке (в отличие от assert),
 * печатает файл/строку/выражение при провале и не останавливает выполнение. */
#define CHECK(cond) do { \
    checks_run++; \
    if (!(cond)) { \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        checks_failed++; \
    } \
} while (0)

/* ---------- валидные карты ---------- */

/* Карта 1: facility=27, card=6947, parity OK. */
static void test_valid_card_1(void) {
    int *a = hexToIntArray("1A0000000000000002363647");
    CHECK(a != NULL);
    if (a == NULL) return;

    CHECK(validate_wiegand_parity(a) == 0);

    int v = -1;
    CHECK(getCardData(a, FACILITY_CODE, &v) == 0);
    CHECK(v == 27);
    CHECK(getCardData(a, CARD_NUMBER, &v) == 0);
    CHECK(v == 6947);

    free(a);
}

/* Карта 2: facility=41, card=19161, parity OK. */
static void test_valid_card_2(void) {
    int *a = hexToIntArray("1A00000000000000005295B2");
    CHECK(a != NULL);
    if (a == NULL) return;

    CHECK(validate_wiegand_parity(a) == 0);

    int v = -1;
    CHECK(getCardData(a, FACILITY_CODE, &v) == 0);
    CHECK(v == 41);
    CHECK(getCardData(a, CARD_NUMBER, &v) == 0);
    CHECK(v == 19161);

    free(a);
}

/* Карта 3: facility=2, card=11321, parity OK. */
static void test_valid_card_3(void) {
    int *a = hexToIntArray("1A0000000000000000045873");
    CHECK(a != NULL);
    if (a == NULL) return;

    CHECK(validate_wiegand_parity(a) == 0);

    int v = -1;
    CHECK(getCardData(a, FACILITY_CODE, &v) == 0);
    CHECK(v == 2);
    CHECK(getCardData(a, CARD_NUMBER, &v) == 0);
    CHECK(v == 11321);

    free(a);
}

/* ---------- негативные: битая чётность ---------- */

/* P0 испорчен: было 02, стало 00 (бит 6 сброшен) → even parity провален. */
static void test_bad_p0(void) {
    int *a = hexToIntArray("1A0000000000000000363647");
    CHECK(a != NULL);
    if (a == NULL) return;
    CHECK(validate_wiegand_parity(a) != 0);
    free(a);
}

/* P1 испорчен: было 47, стало 46 (LSB сброшен) → odd parity провален. */
static void test_bad_p1(void) {
    int *a = hexToIntArray("1A0000000000000002363646");
    CHECK(a != NULL);
    if (a == NULL) return;
    CHECK(validate_wiegand_parity(a) != 0);
    free(a);
}

/* ---------- негативные: невалидный вход ---------- */

static void test_invalid_inputs(void) {
    CHECK(hexToIntArray(NULL) == NULL);
    CHECK(hexToIntArray("") == NULL);
    CHECK(hexToIntArray("ZZ") == NULL);
    CHECK(hexToIntArray("1A000000000000000236364") == NULL);    /* 23 символа */
    CHECK(hexToIntArray("1A0000000000000002363647A") == NULL);  /* 25 символов */
    CHECK(hexToIntArray("1A000000000000000236364G") == NULL);   /* 'G' — не hex */
}

/* ---------- защита от NULL и невалидного enum ---------- */

static void test_null_guards(void) {
    int v = 0;
    CHECK(getCardData(NULL, FACILITY_CODE, &v) == -1);
    CHECK(IntToBin(NULL) == NULL);
    CHECK(validate_wiegand_parity(NULL) != 0);

    int *a = hexToIntArray("1A0000000000000002363647");
    CHECK(a != NULL);
    if (a == NULL) return;

    CHECK(getCardData(a, FACILITY_CODE, NULL) == -1);
    CHECK(getCardData(a, (CardData)999, &v) == -1);

    free(a);
}

/* ---------- IntToBin: точечная проверка битов ---------- */

/* Payload[0]=0x02 → P0 (бит 6 payload) = 1.
 * Payload[3]=0x47 → P1 (бит 31 payload = LSB последнего байта) = 1. */
static void test_int_to_bin(void) {
    int *a = hexToIntArray("1A0000000000000002363647");
    CHECK(a != NULL);
    if (a == NULL) return;

    char *bits = IntToBin(a);
    CHECK(bits != NULL);
    if (bits != NULL) {
        CHECK(bits[8 * LEN_BYTE + 6] == 1);    /* bits[70] — P0 */
        CHECK(bits[11 * LEN_BYTE + 7] == 1);   /* bits[95] — P1 */
        free(bits);
    }
    free(a);
}

/* ---------- точка входа ---------- */

int main(void) {
    test_valid_card_1();
    test_valid_card_2();
    test_valid_card_3();
    test_bad_p0();
    test_bad_p1();
    test_invalid_inputs();
    test_null_guards();
    test_int_to_bin();

    if (checks_failed == 0) {
        printf("All tests passed: %d checks\n", checks_run);
        return 0;
    }
    fprintf(stderr, "%d of %d checks failed\n", checks_failed, checks_run);
    return 1;
}