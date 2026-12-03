#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hex_codec.h"
#include "wiegand.h"
#include "card_file.h"

static int checks_run    = 0;
static int checks_failed = 0;

#define CHECK(cond) do { \
    checks_run++; \
    if (!(cond)) { \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        checks_failed++; \
    } \
} while (0)

/* ---------- hex_codec ---------- */

static void test_hex_char_to_int(void) {
    CHECK(hex_char_to_int('0') == 0);
    CHECK(hex_char_to_int('9') == 9);
    CHECK(hex_char_to_int('A') == 10);
    CHECK(hex_char_to_int('F') == 15);
    CHECK(hex_char_to_int('a') == 10);
    CHECK(hex_char_to_int('f') == 15);
    CHECK(hex_char_to_int('G') == -1);
    CHECK(hex_char_to_int(' ') == -1);
}

static void test_hex_to_bytes(void) {
    uint8_t buf[3];

    CHECK(hex_to_bytes("1A2B3C", 6, buf) == 0);
    CHECK(buf[0] == 0x1A && buf[1] == 0x2B && buf[2] == 0x3C);

    CHECK(hex_to_bytes("1a2b3c", 6, buf) == 0);
    CHECK(buf[0] == 0x1A);

    CHECK(hex_to_bytes(NULL, 6, buf) == -1);
    CHECK(hex_to_bytes("1A2B3C", 6, NULL) == -1);
    CHECK(hex_to_bytes("1A2B3C", 3, buf) == -1);
    CHECK(hex_to_bytes("1A2B3",   6, buf) == -1);
    CHECK(hex_to_bytes("1A2B3C4", 6, buf) == -1);
    CHECK(hex_to_bytes("1A2B3G",  6, buf) == -1);
}

static void test_bytes_to_hex(void) {
    uint8_t bytes[] = {0x1A, 0x00, 0x2B};
    char *hex = bytes_to_hex(bytes, 3);
    CHECK(hex != NULL);
    if (hex != NULL) {
        CHECK(strcmp(hex, "1A002B") == 0);
        free(hex);
    }
    CHECK(bytes_to_hex(NULL, 3) == NULL);
}

/* ---------- wiegand: карты ---------- */

static void test_wiegand_card(const char *hex, int expect_f, int expect_c) {
    uint8_t card[WIEGAND_CARD_BYTES];
    CHECK(hex_to_bytes(hex, WIEGAND_CARD_HEX_LEN, card) == 0);
    CHECK(wiegand_validate_frame(card) == WIEGAND_OK);

    int v = -1;
    CHECK(wiegand_extract_field(card, WIEGAND_FIELD_FACILITY, &v) == 0);
    CHECK(v == expect_f);
    CHECK(wiegand_extract_field(card, WIEGAND_FIELD_CARD, &v) == 0);
    CHECK(v == expect_c);
}

static void test_wiegand_cards(void) {
    test_wiegand_card("1A0000000000000002363647", 27, 6947);
    test_wiegand_card("1A00000000000000005295B2", 41, 19161);
    test_wiegand_card("1A0000000000000000045873", 2,  11321);
}

static void test_wiegand_bad_parity(void) {
    uint8_t card[WIEGAND_CARD_BYTES];

    CHECK(hex_to_bytes("1A0000000000000000363647", WIEGAND_CARD_HEX_LEN, card) == 0);
    CHECK(wiegand_validate_parity(card) != 0);
    CHECK(wiegand_validate_frame(card) == WIEGAND_ERR_PARITY);

    CHECK(hex_to_bytes("1A0000000000000002363646", WIEGAND_CARD_HEX_LEN, card) == 0);
    CHECK(wiegand_validate_parity(card) != 0);
    CHECK(wiegand_validate_frame(card) == WIEGAND_ERR_PARITY);
}

static void test_wiegand_bad_header(void) {
    uint8_t card[WIEGAND_CARD_BYTES];

    CHECK(hex_to_bytes("FF0000000000000002363647", WIEGAND_CARD_HEX_LEN, card) == 0);
    CHECK(wiegand_validate_header(card) != 0);
    CHECK(wiegand_validate_parity(card) == 0);
    CHECK(wiegand_validate_frame(card) == WIEGAND_ERR_HEADER);

    CHECK(hex_to_bytes("1A0000000000010002363647", WIEGAND_CARD_HEX_LEN, card) == 0);
    CHECK(wiegand_validate_header(card) != 0);
    CHECK(wiegand_validate_frame(card) == WIEGAND_ERR_HEADER);

    CHECK(hex_to_bytes("1A0000000000000002363647", WIEGAND_CARD_HEX_LEN, card) == 0);
    CHECK(wiegand_validate_header(card) == 0);
    CHECK(wiegand_validate_parity(card) == 0);
    CHECK(wiegand_validate_frame(card) == WIEGAND_OK);
}

static void test_wiegand_null_guards(void) {
    int v = 0;
    CHECK(wiegand_validate_header(NULL) != 0);
    CHECK(wiegand_validate_parity(NULL) != 0);
    CHECK(wiegand_validate_frame(NULL) == WIEGAND_ERR_INVALID_ARG);
    CHECK(wiegand_extract_field(NULL, WIEGAND_FIELD_FACILITY, &v) == -1);
    CHECK(wiegand_encode_fields(0, 0, NULL) == -1);

    uint8_t card[WIEGAND_CARD_BYTES];
    CHECK(hex_to_bytes("1A0000000000000002363647", WIEGAND_CARD_HEX_LEN, card) == 0);
    CHECK(wiegand_extract_field(card, WIEGAND_FIELD_FACILITY, NULL) == -1);
    CHECK(wiegand_extract_field(card, (WiegandField)999, &v) == -1);
}

static void test_wiegand_encode_fields(void) {
    struct { int f; int c; } cases[] = {
        {27, 6947}, {41, 19161}, {2, 11321},
        {0, 0}, {0xFF, 0xFFFF}
    };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        uint8_t card[WIEGAND_CARD_BYTES];
        CHECK(wiegand_encode_fields(cases[i].f, cases[i].c, card) == 0);
        CHECK(wiegand_validate_frame(card) == WIEGAND_OK);

        int f = -1, c = -1;
        CHECK(wiegand_extract_field(card, WIEGAND_FIELD_FACILITY, &f) == 0);
        CHECK(f == cases[i].f);
        CHECK(wiegand_extract_field(card, WIEGAND_FIELD_CARD, &c) == 0);
        CHECK(c == cases[i].c);
    }

    uint8_t card[WIEGAND_CARD_BYTES];
    CHECK(wiegand_encode_fields(-1,    0,      card) == -1);
    CHECK(wiegand_encode_fields(0x100, 0,      card) == -1);
    CHECK(wiegand_encode_fields(0,    -1,      card) == -1);
    CHECK(wiegand_encode_fields(0,    0x10000, card) == -1);
}

static void test_wiegand_full_to_compact(void) {
    struct { const char *full; const char *compact; } cases[] = {
        { "1A0000000000000002363647", "1B1B23" },
        { "1A00000000000000005295B2", "294AD9" },
        { "1A0000000000000000045873", "022C39" },
    };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        char compact[WIEGAND_COMPACT_HEX_LEN + 1];
        CHECK(wiegand_full_to_compact(cases[i].full, compact) == WIEGAND_OK);
        CHECK(strcmp(compact, cases[i].compact) == 0);
    }

    char compact[WIEGAND_COMPACT_HEX_LEN + 1];
    CHECK(wiegand_full_to_compact(NULL, compact) == WIEGAND_ERR_INVALID_ARG);
    CHECK(wiegand_full_to_compact("1A0000000000000002363647", NULL) == WIEGAND_ERR_INVALID_ARG);
    CHECK(wiegand_full_to_compact("1A000000000000000236364",  compact) == WIEGAND_ERR_INVALID_HEX);
    CHECK(wiegand_full_to_compact("1A000000000000000236364G", compact) == WIEGAND_ERR_INVALID_HEX);
    CHECK(wiegand_full_to_compact("1A0000000000000000363647", compact) == WIEGAND_ERR_PARITY);
    CHECK(wiegand_full_to_compact("FF0000000000000002363647", compact) == WIEGAND_ERR_HEADER);
    CHECK(wiegand_full_to_compact("1A0000000000010002363647", compact) == WIEGAND_ERR_HEADER);
}

static void test_wiegand_compact_to_full(void) {
    struct { const char *compact; const char *full; } cases[] = {
        { "1B1B23", "1A0000000000000002363647" },
        { "294AD9", "1A00000000000000005295B2" },
        { "022C39", "1A0000000000000000045873" },
        { "1b1b23", "1A0000000000000002363647" },
        { "294ad9", "1A00000000000000005295B2" },
    };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        char full[WIEGAND_CARD_HEX_LEN + 1];
        CHECK(wiegand_compact_to_full(cases[i].compact, full) == WIEGAND_OK);
        CHECK(strcmp(full, cases[i].full) == 0);
    }

    char full[WIEGAND_CARD_HEX_LEN + 1];
    CHECK(wiegand_compact_to_full(NULL, full) == WIEGAND_ERR_INVALID_ARG);
    CHECK(wiegand_compact_to_full("1B1B23", NULL) == WIEGAND_ERR_INVALID_ARG);
    CHECK(wiegand_compact_to_full("1B1B2",  full) == WIEGAND_ERR_INVALID_HEX);
    CHECK(wiegand_compact_to_full("1B1B234", full) == WIEGAND_ERR_INVALID_HEX);
    CHECK(wiegand_compact_to_full("ZZZZZZ",  full) == WIEGAND_ERR_INVALID_HEX);
}

static void test_wiegand_roundtrip(void) {
    static const char *cards[] = {
        "1A0000000000000002363647",
        "1A00000000000000005295B2",
        "1A0000000000000000045873",
    };
    for (size_t i = 0; i < sizeof(cards) / sizeof(cards[0]); i++) {
        char compact[WIEGAND_COMPACT_HEX_LEN + 1];
        CHECK(wiegand_full_to_compact(cards[i], compact) == WIEGAND_OK);
        char full[WIEGAND_CARD_HEX_LEN + 1];
        CHECK(wiegand_compact_to_full(compact, full) == WIEGAND_OK);
        CHECK(strcmp(full, cards[i]) == 0);
    }
}

/* ---------- wiegand_to_bits (caller-buffer) ---------- */

static void test_wiegand_to_bits(void) {
    uint8_t card[WIEGAND_CARD_BYTES];
    CHECK(hex_to_bytes("1A0000000000000002363647", WIEGAND_CARD_HEX_LEN, card) == 0);

    char bits[WIEGAND_CARD_BYTES * 8];
    CHECK(wiegand_to_bits(card, WIEGAND_CARD_BYTES, bits) == WIEGAND_OK);
    CHECK(bits[8 * 8 + 6] == 1);   /* P0 */
    CHECK(bits[11 * 8 + 7] == 1);  /* P1 */

    CHECK(wiegand_to_bits(NULL, 12, bits) == WIEGAND_ERR_INVALID_ARG);
    CHECK(wiegand_to_bits(card, 0,  bits) == WIEGAND_ERR_INVALID_ARG);
    CHECK(wiegand_to_bits(card, -1, bits) == WIEGAND_ERR_INVALID_ARG);
    CHECK(wiegand_to_bits(card, 12, NULL) == WIEGAND_ERR_INVALID_ARG);
}

/* ---------- card_file ---------- */

static FILE *mkstream(const char *content) {
    FILE *f = tmpfile();
    if (f == NULL) return NULL;
    fputs(content, f);
    rewind(f);
    return f;
}

static void test_card_file_stream_valid(void) {
    FILE *f = mkstream(
        "# comment\n"
        "\n"
        "1A0000000000000002363647\n"
        "1B1B23\n"
        "  1a00000000000000005295b2  \n");
    CHECK(f != NULL);
    if (f == NULL) return;

    CardList list;
    card_list_init(&list);
    CHECK(card_file_load_stream(f, "test", CARD_FILE_NONE, &list) == WIEGAND_OK);
    fclose(f);

    CHECK(list.count == 3);
    if (list.count == 3) {
        CHECK(strcmp(list.items[0].code, "1A0000000000000002363647") == 0);
        CHECK(list.items[0].line_no == 3);
        CHECK(strcmp(list.items[1].code, "1A0000000000000002363647") == 0);
        CHECK(list.items[1].line_no == 4);
        CHECK(strcmp(list.items[2].code, "1A00000000000000005295B2") == 0);
        CHECK(list.items[2].line_no == 5);
    }
    card_list_free(&list);
}

static void test_card_file_stream_bad_lines(void) {
    FILE *f = mkstream(
        "1A0000000000000002363647\n"
        "ZZZZZZ\n"
        "12345\n"
        "1A000000000000000236364Z\n"
        "1B1B23 1A0000000000000002363647\n"
        "1B1B23\n");
    CHECK(f != NULL);
    if (f == NULL) return;

    CardList list;
    card_list_init(&list);
    CHECK(card_file_load_stream(f, "test", CARD_FILE_NONE, &list) == WIEGAND_OK);
    fclose(f);

    CHECK(list.count == 2);
    if (list.count == 2) {
        CHECK(list.items[0].line_no == 1);
        CHECK(list.items[1].line_no == 6);
    }
    card_list_free(&list);
}

static void test_card_file_stream_empty(void) {
    FILE *f = mkstream("");
    CHECK(f != NULL);
    if (f == NULL) return;

    CardList list;
    card_list_init(&list);
    CHECK(card_file_load_stream(f, "test", CARD_FILE_NONE, &list) == WIEGAND_OK);
    fclose(f);
    CHECK(list.count == 0);
    CHECK(list.items == NULL);
    card_list_free(&list);
}

static void test_card_file_stream_comments_only(void) {
    FILE *f = mkstream("# all comments\n# nothing else\n");
    CHECK(f != NULL);
    if (f == NULL) return;

    CardList list;
    card_list_init(&list);
    CHECK(card_file_load_stream(f, "test", CARD_FILE_NONE, &list) == WIEGAND_OK);
    fclose(f);
    CHECK(list.count == 0);
    card_list_free(&list);
}

static void test_card_file_stream_long_comment(void) {
    char content[256];
    content[0] = '#';
    memset(content + 1, 'x', 200);
    content[201] = '\n';
    content[202] = '1';
    content[203] = 'B';
    content[204] = '1';
    content[205] = 'B';
    content[206] = '2';
    content[207] = '3';
    content[208] = '\n';
    content[209] = '\0';

    FILE *f = mkstream(content);
    CHECK(f != NULL);
    if (f == NULL) return;

    CardList list;
    card_list_init(&list);
    CHECK(card_file_load_stream(f, "test", CARD_FILE_NONE, &list) == WIEGAND_OK);
    fclose(f);

    CHECK(list.count == 1);
    if (list.count == 1) {
        CHECK(list.items[0].line_no == 2);
        CHECK(strcmp(list.items[0].code, "1A0000000000000002363647") == 0);
    }
    card_list_free(&list);
}

static void test_card_file_null_args(void) {
    CardList list;
    card_list_init(&list);
    CHECK(card_file_load(NULL, CARD_FILE_NONE, &list) == WIEGAND_ERR_INVALID_ARG);
    CHECK(card_file_load_stream(NULL, "x", CARD_FILE_NONE, &list) == WIEGAND_ERR_INVALID_ARG);

    FILE *f = mkstream("1B1B23\n");
    CHECK(f != NULL);
    if (f != NULL) {
        CHECK(card_file_load_stream(f, "x", CARD_FILE_NONE, NULL) == WIEGAND_ERR_INVALID_ARG);
        fclose(f);
    }

    CHECK(card_file_load("/nonexistent/path/xyz", CARD_FILE_NONE, &list) == WIEGAND_ERR_IO);
    card_list_free(NULL);
    card_list_free(&list);
}

/* «load» = «replace»: неудачный fopen освобождает старое содержимое.
 * Утечку на этом пути ловит sanitize-сборка (LSAN). */
static void test_card_file_load_failure_clears_list(void) {
    CardList list;
    card_list_init(&list);

    FILE *f = mkstream("1B1B23\n");
    CHECK(f != NULL);
    if (f == NULL) { card_list_free(&list); return; }
    CHECK(card_file_load_stream(f, "populate", CARD_FILE_NONE, &list) == WIEGAND_OK);
    fclose(f);
    CHECK(list.count == 1);

    CHECK(card_file_load("/nonexistent/path/xyz", CARD_FILE_NONE, &list) == WIEGAND_ERR_IO);
    CHECK(list.items == NULL && list.count == 0 && list.capacity == 0);
    card_list_free(&list);
}

static void test_card_list_contract(void) {
    CardList list = {0};

    FILE *f1 = mkstream("1B1B23\n");
    CHECK(f1 != NULL);
    if (f1 == NULL) return;
    CHECK(card_file_load_stream(f1, "a", CARD_FILE_NONE, &list) == WIEGAND_OK);
    fclose(f1);
    CHECK(list.count == 1);

    FILE *f2 = mkstream("294AD9\n022C39\n");
    CHECK(f2 != NULL);
    if (f2 == NULL) { card_list_free(&list); return; }
    CHECK(card_file_load_stream(f2, "b", CARD_FILE_NONE, &list) == WIEGAND_OK);
    fclose(f2);
    CHECK(list.count == 2);
    CHECK(strcmp(list.items[0].code, "1A00000000000000005295B2") == 0);
    CHECK(strcmp(list.items[1].code, "1A0000000000000000045873") == 0);

    card_list_free(&list);
    CHECK(list.items == NULL && list.count == 0 && list.capacity == 0);
}

/* ---------- card_file: строгий режим ---------- */

static void test_card_file_strict_mode(void) {
    /* Файл содержит 1 валидную карту, 1 битую по header, 1 битую по parity
     * и 1 валидную compact. В строгом режиме загрузятся только две валидные. */
    FILE *f = mkstream(
        "1A0000000000000002363647\n"
        "FF0000000000000002363647\n"
        "1A0000000000000000363647\n"
        "1B1B23\n");
    CHECK(f != NULL);
    if (f == NULL) return;

    CardList list;
    card_list_init(&list);
    CHECK(card_file_load_stream(f, "strict", CARD_FILE_VALIDATE_PARITY, &list) == WIEGAND_OK);
    fclose(f);

    CHECK(list.count == 2);
    if (list.count == 2) {
        CHECK(list.items[0].line_no == 1);
        CHECK(strcmp(list.items[0].code, "1A0000000000000002363647") == 0);
        CHECK(list.items[1].line_no == 4);
        CHECK(strcmp(list.items[1].code, "1A0000000000000002363647") == 0);
    }
    card_list_free(&list);

    /* Тот же вход в нестрогом режиме — все 4 попадают в список. */
    FILE *f2 = mkstream(
        "1A0000000000000002363647\n"
        "FF0000000000000002363647\n"
        "1A0000000000000000363647\n"
        "1B1B23\n");
    CHECK(f2 != NULL);
    if (f2 == NULL) return;

    CardList list2;
    card_list_init(&list2);
    CHECK(card_file_load_stream(f2, "loose", CARD_FILE_NONE, &list2) == WIEGAND_OK);
    fclose(f2);
    CHECK(list2.count == 4);
    card_list_free(&list2);
}

/* ---------- card_file: дедупликация ---------- */

static void test_card_file_dedup(void) {
    static const char *content =
        "1A0000000000000002363647\n"   /* 1: card A (full)        */
        "1B1B23\n"                     /* 2: card A (compact)     — dup */
        "1A00000000000000005295B2\n"   /* 3: card B (full)        */
        "1A0000000000000002363647\n"   /* 4: card A (full) again  — dup */
        "022C39\n";                    /* 5: card C (compact)     */

    /* Без dedup — все 5 записей */
    FILE *f1 = mkstream(content);
    CHECK(f1 != NULL);
    if (f1 == NULL) return;
    CardList l1;
    card_list_init(&l1);
    CHECK(card_file_load_stream(f1, "nod", CARD_FILE_NONE, &l1) == WIEGAND_OK);
    fclose(f1);
    CHECK(l1.count == 5);
    card_list_free(&l1);

    /* С dedup — 3 уникальные, порядок первого вхождения сохранён */
    FILE *f2 = mkstream(content);
    CHECK(f2 != NULL);
    if (f2 == NULL) return;
    CardList l2;
    card_list_init(&l2);
    CHECK(card_file_load_stream(f2, "ded", CARD_FILE_DEDUP, &l2) == WIEGAND_OK);
    fclose(f2);
    CHECK(l2.count == 3);
    if (l2.count == 3) {
        CHECK(strcmp(l2.items[0].code, "1A0000000000000002363647") == 0);
        CHECK(l2.items[0].line_no == 1);
        CHECK(strcmp(l2.items[1].code, "1A00000000000000005295B2") == 0);
        CHECK(l2.items[1].line_no == 3);
        CHECK(strcmp(l2.items[2].code, "1A0000000000000000045873") == 0);
        CHECK(l2.items[2].line_no == 5);
    }
    card_list_free(&l2);

    /* Dedup + strict работают вместе: битый кадр режется по strict,
     * дубль валидного — по dedup. */
    FILE *f3 = mkstream(
        "1A0000000000000002363647\n"
        "FF0000000000000002363647\n"   /* strict: header */
        "1B1B23\n");                   /* dedup: card A compact */
    CHECK(f3 != NULL);
    if (f3 == NULL) return;
    CardList l3;
    card_list_init(&l3);
    CHECK(card_file_load_stream(f3, "s+d",
                                CARD_FILE_VALIDATE_PARITY | CARD_FILE_DEDUP,
                                &l3) == WIEGAND_OK);
    fclose(f3);
    CHECK(l3.count == 1);
    if (l3.count == 1) {
        CHECK(strcmp(l3.items[0].code, "1A0000000000000002363647") == 0);
        CHECK(l3.items[0].line_no == 1);
    }
    card_list_free(&l3);
}

/* ---------- точка входа ---------- */

int main(void) {
    test_hex_char_to_int();
    test_hex_to_bytes();
    test_bytes_to_hex();

    test_wiegand_cards();
    test_wiegand_bad_parity();
    test_wiegand_bad_header();
    test_wiegand_null_guards();
    test_wiegand_encode_fields();
    test_wiegand_full_to_compact();
    test_wiegand_compact_to_full();
    test_wiegand_roundtrip();

    test_wiegand_to_bits();

    test_card_file_stream_valid();
    test_card_file_stream_bad_lines();
    test_card_file_stream_empty();
    test_card_file_stream_comments_only();
    test_card_file_stream_long_comment();
    test_card_file_null_args();
    test_card_file_load_failure_clears_list();
    test_card_list_contract();
    test_card_file_strict_mode();
    test_card_file_dedup();

    if (checks_failed == 0) {
        printf("All tests passed: %d checks\n", checks_run);
        return 0;
    }
    fprintf(stderr, "%d of %d checks failed\n", checks_failed, checks_run);
    return 1;
}