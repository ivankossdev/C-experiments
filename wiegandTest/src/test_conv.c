#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "conv.h"

static int checks_run    = 0;
static int checks_failed = 0;

#define CHECK(cond) do { \
    checks_run++; \
    if (!(cond)) { \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        checks_failed++; \
    } \
} while (0)

/* ---------- валидные карты ---------- */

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

static void test_bad_p0(void) {
    int *a = hexToIntArray("1A0000000000000000363647");
    CHECK(a != NULL);
    if (a == NULL) return;
    CHECK(validate_wiegand_parity(a) != 0);
    free(a);
}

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
    CHECK(hexToIntArray("1A000000000000000236364") == NULL);
    CHECK(hexToIntArray("1A0000000000000002363647A") == NULL);
    CHECK(hexToIntArray("1A000000000000000236364G") == NULL);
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

/* ---------- IntToBin ---------- */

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

/* ---------- intArrayToHex ---------- */

static void test_intarray_to_hex(void) {
    CHECK(intArrayToHex(NULL) == NULL);

    int *a = hexToIntArray("1A0000000000000002363647");
    CHECK(a != NULL);
    if (a == NULL) return;

    char *hex = intArrayToHex(a);
    CHECK(hex != NULL);
    if (hex != NULL) {
        CHECK(strcmp(hex, "1A0000000000000002363647") == 0);
        free(hex);
    }
    free(a);

    /* Массив с выходом за диапазон байта должен давать NULL. */
    int bad[LEN_HEX_ARRAY] = {0};
    bad[5] = 0x100;
    CHECK(intArrayToHex(bad) == NULL);
    bad[5] = -1;
    CHECK(intArrayToHex(bad) == NULL);
}

/* ---------- buildCardIntArray ---------- */

static void test_build_card_int_array(void) {
    /* Известные значения из примеров. */
    int *a = buildCardIntArray(27, 6947);
    CHECK(a != NULL);
    if (a != NULL) {
        CHECK(validate_wiegand_parity(a) == 0);
        int f = -1, c = -1;
        CHECK(getCardData(a, FACILITY_CODE, &f) == 0);
        CHECK(f == 27);
        CHECK(getCardData(a, CARD_NUMBER, &c) == 0);
        CHECK(c == 6947);
        free(a);
    }

    a = buildCardIntArray(41, 19161);
    CHECK(a != NULL);
    if (a != NULL) {
        CHECK(validate_wiegand_parity(a) == 0);
        free(a);
    }

    a = buildCardIntArray(2, 11321);
    CHECK(a != NULL);
    if (a != NULL) {
        CHECK(validate_wiegand_parity(a) == 0);
        free(a);
    }

    /* Границы. */
    CHECK(buildCardIntArray(-1, 0) == NULL);
    CHECK(buildCardIntArray(0x100, 0) == NULL);
    CHECK(buildCardIntArray(0, -1) == NULL);
    CHECK(buildCardIntArray(0, 0x10000) == NULL);

    /* Краевые допустимые значения — валидные. */
    a = buildCardIntArray(0, 0);
    CHECK(a != NULL);
    if (a != NULL) { CHECK(validate_wiegand_parity(a) == 0); free(a); }

    a = buildCardIntArray(0xFF, 0xFFFF);
    CHECK(a != NULL);
    if (a != NULL) { CHECK(validate_wiegand_parity(a) == 0); free(a); }
}

/* ---------- compactToFullHex ---------- */

static void test_compact_to_full(void) {
    struct { const char *compact; const char *full; } cases[] = {
        { "1B1B23", "1A0000000000000002363647" },
        { "294AD9", "1A00000000000000005295B2" },
        { "022C39", "1A0000000000000000045873" },
        /* lowercase */
        { "1b1b23", "1A0000000000000002363647" },
        { "294ad9", "1A00000000000000005295B2" },
    };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        char *full = compactToFullHex(cases[i].compact);
        CHECK(full != NULL);
        if (full != NULL) {
            CHECK(strcmp(full, cases[i].full) == 0);
            free(full);
        }
    }
}

static void test_compact_to_full_invalid(void) {
    CHECK(compactToFullHex(NULL) == NULL);
    CHECK(compactToFullHex("") == NULL);
    CHECK(compactToFullHex("1B1B2") == NULL);      /* 5 символов */
    CHECK(compactToFullHex("1B1B234") == NULL);    /* 7 символов */
    CHECK(compactToFullHex("1B1B2G") == NULL);     /* 'G' — не hex */
    CHECK(compactToFullHex("ZZZZZZ") == NULL);
    CHECK(compactToFullHex("------") == NULL);
}

/* ---------- полный round-trip: full -> int -> hex ---------- */

static void test_roundtrip_full_hex(void) {
    static const char *cards[] = {
        "1A0000000000000002363647",
        "1A00000000000000005295B2",
        "1A0000000000000000045873",
    };
    for (size_t i = 0; i < sizeof(cards) / sizeof(cards[0]); i++) {
        int *a = hexToIntArray(cards[i]);
        CHECK(a != NULL);
        if (a == NULL) continue;

        char *hex = intArrayToHex(a);
        CHECK(hex != NULL);
        if (hex != NULL) {
            CHECK(strcmp(hex, cards[i]) == 0);
            free(hex);
        }
        free(a);
    }
}

/* ---------- reverse_transformation ---------- */

static void test_reverse_transformation(void) {
    CHECK(reverse_transformation("1B1B23") == 0);
    CHECK(reverse_transformation("294AD9") == 0);
    CHECK(reverse_transformation(NULL) == -1);
    CHECK(reverse_transformation("ZZZZZZ") == -1);
    CHECK(reverse_transformation("1B1B2") == -1);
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

    test_intarray_to_hex();
    test_build_card_int_array();
    test_compact_to_full();
    test_compact_to_full_invalid();
    test_roundtrip_full_hex();
    test_reverse_transformation();

    if (checks_failed == 0) {
        printf("All tests passed: %d checks\n", checks_run);
        return 0;
    }
    fprintf(stderr, "%d of %d checks failed\n", checks_failed, checks_run);
    return 1;
}