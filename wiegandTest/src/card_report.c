#include "card_report.h"
#include "hex_codec.h"
#include "wiegand.h"
#include <stdio.h>
#include <stdlib.h>

static void print_bit_string(const char *bits, int n_bytes) {
    if (bits == NULL) return;
    int total = n_bytes * 8;
    for (int i = 0; i < total; i++) {
        putchar('0' + bits[i]);
        if (i % 8 == 7) putchar(' ');
    }
    putchar('\n');
}

int card_report_full(const char *full_hex) {
    if (full_hex == NULL) {
        fprintf(stderr, "card_report_full: NULL input\n");
        return -1;
    }

    uint8_t card[WIEGAND_CARD_BYTES];
    if (hex_to_bytes(full_hex, WIEGAND_CARD_HEX_LEN, card) != 0) {
        fprintf(stderr, "card_report_full: invalid hex input \"%s\"\n", full_hex);
        return -1;
    }

    printf("Wiegand raw:");
    for (int i = 0; i < WIEGAND_CARD_BYTES; i++) {
        printf(" %02X", (unsigned)card[i]);
    }
    printf("\n");

    char bits[WIEGAND_CARD_BYTES * 8];
    if (wiegand_to_bits(card, WIEGAND_CARD_BYTES, bits) == WIEGAND_OK) {
        print_bit_string(bits, WIEGAND_CARD_BYTES);
    }

    WiegandStatus st = wiegand_validate_frame(card);
    if (st == WIEGAND_ERR_HEADER) {
        fprintf(stderr,
                "card_report_full: invalid Wiegand header "
                "(expected 0x%02X + 7×00), card rejected\n",
                WIEGAND_HEADER_BYTE0);
        return -1;
    }
    if (st == WIEGAND_ERR_PARITY) {
        fprintf(stderr,
                "card_report_full: Wiegand parity check failed, card rejected\n");
        return -1;
    }
    if (st != WIEGAND_OK) {
        fprintf(stderr, "card_report_full: validation failed (%d)\n", (int)st);
        return -1;
    }

    printf("HEADER        OK (0x%02X + 7×00)\n", WIEGAND_HEADER_BYTE0);
    printf("PARITY        OK (P0=even, P1=odd)\n");

    int facility = 0, number = 0;
    if (wiegand_extract_field(card, WIEGAND_FIELD_FACILITY, &facility) != 0 ||
        wiegand_extract_field(card, WIEGAND_FIELD_CARD,     &number)   != 0) {
        fprintf(stderr, "card_report_full: extract failed\n");
        return -1;
    }

    printf("FACILITY_CODE DEC %d, HEX 0x%x\n", facility, (unsigned)facility);
    printf("CARD_NUMBER   DEC %d, HEX 0x%x\n", number,   (unsigned)number);
    printf("\n");
    return 0;
}

int card_report_compact(const char *compact_hex) {
    if (compact_hex == NULL) {
        fprintf(stderr, "card_report_compact: NULL input\n");
        return -1;
    }

    char full[WIEGAND_CARD_HEX_LEN + 1];
    if (wiegand_compact_to_full(compact_hex, full) != WIEGAND_OK) {
        fprintf(stderr, "card_report_compact: invalid compact code \"%s\"\n",
                compact_hex);
        return -1;
    }

    printf("Compact input:  %s\n", compact_hex);
    printf("Full card code: %s\n", full);
    return 0;
}