#include "wiegand.h"
#include "hex_codec.h"
#include <stdlib.h>
#include <string.h>

static int payload_bit(const uint8_t *card, int bit_pos) {
    int byte_idx    = WIEGAND_PAYLOAD_OFFSET + bit_pos / 8;
    int bit_in_byte = 7 - (bit_pos % 8);
    return (card[byte_idx] >> bit_in_byte) & 1;
}

static void set_payload_bit(uint8_t *card, int bit_pos, int value) {
    int byte_idx    = WIEGAND_PAYLOAD_OFFSET + bit_pos / 8;
    int bit_in_byte = 7 - (bit_pos % 8);
    if (value & 1) {
        card[byte_idx] |=  (uint8_t)(1u << bit_in_byte);
    } else {
        card[byte_idx] &= (uint8_t)~(1u << bit_in_byte);
    }
}

int wiegand_validate_header(const uint8_t *card) {
    if (card == NULL) return -1;
    if (card[0] != WIEGAND_HEADER_BYTE0) return -1;
    for (int i = 1; i < WIEGAND_PAYLOAD_OFFSET; i++) {
        if (card[i] != 0) return -1;
    }
    return 0;
}

int wiegand_validate_parity(const uint8_t *card) {
    if (card == NULL) return -1;

    int p0     = payload_bit(card, WIEGAND_PARITY_P0_BIT);
    int xor_p0 = 0;
    for (int b = WIEGAND_BIT_START; b <= WIEGAND_PARITY_P0_END; b++) {
        xor_p0 ^= payload_bit(card, b);
    }
    if (p0 != xor_p0) return -1;

    int p1     = payload_bit(card, WIEGAND_PARITY_P1_BIT);
    int xor_p1 = 0;
    for (int b = WIEGAND_PARITY_P1_START; b <= WIEGAND_PARITY_P1_END; b++) {
        xor_p1 ^= payload_bit(card, b);
    }
    if (p1 == xor_p1) return -1;

    return 0;
}

WiegandStatus wiegand_validate_frame(const uint8_t *card) {
    if (card == NULL) return WIEGAND_ERR_INVALID_ARG;
    if (wiegand_validate_header(card) != 0) return WIEGAND_ERR_HEADER;
    if (wiegand_validate_parity(card) != 0) return WIEGAND_ERR_PARITY;
    return WIEGAND_OK;
}

int wiegand_extract_field(const uint8_t *card, WiegandField field, int *out_value) {
    if (card == NULL || out_value == NULL) return -1;

    int result = 0;
    if (field == WIEGAND_FIELD_FACILITY) {
        for (int i = 0; i < WIEGAND_FACILITY_BITS; i++) {
            result = (result << 1) | payload_bit(card, WIEGAND_BIT_START + i);
        }
    } else if (field == WIEGAND_FIELD_CARD) {
        for (int i = 0; i < WIEGAND_CARD_BITS; i++) {
            result = (result << 1) | payload_bit(card, WIEGAND_CARD_START + i);
        }
    } else {
        return -1;
    }

    *out_value = result;
    return 0;
}

int wiegand_encode_fields(int facility, int card, uint8_t *out) {
    if (out == NULL) return -1;
    if (facility < 0 || facility > 0xFF)   return -1;
    if (card     < 0 || card     > 0xFFFF) return -1;

    memset(out, 0, WIEGAND_CARD_BYTES);
    out[0] = WIEGAND_HEADER_BYTE0;

    for (int i = 0; i < WIEGAND_FACILITY_BITS; i++) {
        set_payload_bit(out, WIEGAND_BIT_START + i,
                        (facility >> (WIEGAND_FACILITY_BITS - 1 - i)) & 1);
    }
    for (int i = 0; i < WIEGAND_CARD_BITS; i++) {
        set_payload_bit(out, WIEGAND_CARD_START + i,
                        (card >> (WIEGAND_CARD_BITS - 1 - i)) & 1);
    }

    int p0 = 0;
    for (int b = WIEGAND_BIT_START; b <= WIEGAND_PARITY_P0_END; b++) {
        p0 ^= payload_bit(out, b);
    }
    set_payload_bit(out, WIEGAND_PARITY_P0_BIT, p0);

    int p1_xor = 0;
    for (int b = WIEGAND_PARITY_P1_START; b <= WIEGAND_PARITY_P1_END; b++) {
        p1_xor ^= payload_bit(out, b);
    }
    set_payload_bit(out, WIEGAND_PARITY_P1_BIT, p1_xor ^ 1);

    return 0;
}

WiegandStatus wiegand_full_to_compact(const char *full_hex, char *out) {
    if (full_hex == NULL || out == NULL) return WIEGAND_ERR_INVALID_ARG;

    uint8_t card[WIEGAND_CARD_BYTES];
    if (hex_to_bytes(full_hex, WIEGAND_CARD_HEX_LEN, card) != 0)
        return WIEGAND_ERR_INVALID_HEX;

    WiegandStatus st = wiegand_validate_frame(card);
    if (st != WIEGAND_OK) return st;

    int facility = 0, number = 0;
    if (wiegand_extract_field(card, WIEGAND_FIELD_FACILITY, &facility) != 0 ||
        wiegand_extract_field(card, WIEGAND_FIELD_CARD,     &number)   != 0)
        return WIEGAND_ERR_INVALID_ARG;

    static const char digits[] = "0123456789ABCDEF";
    out[0] = digits[(facility >> 4) & 0x0F];
    out[1] = digits[ facility       & 0x0F];
    out[2] = digits[(number   >> 12) & 0x0F];
    out[3] = digits[(number   >> 8)  & 0x0F];
    out[4] = digits[(number   >> 4)  & 0x0F];
    out[5] = digits[ number          & 0x0F];
    out[6] = '\0';
    return WIEGAND_OK;
}

WiegandStatus wiegand_compact_to_full(const char *compact_hex, char *out) {
    if (compact_hex == NULL || out == NULL) return WIEGAND_ERR_INVALID_ARG;

    const char *nul = memchr(compact_hex, '\0', WIEGAND_COMPACT_HEX_LEN + 1);
    if (nul == NULL || (size_t)(nul - compact_hex) != WIEGAND_COMPACT_HEX_LEN)
        return WIEGAND_ERR_INVALID_HEX;

    for (int i = 0; i < WIEGAND_COMPACT_HEX_LEN; i++) {
        if (hex_char_to_int(compact_hex[i]) < 0) return WIEGAND_ERR_INVALID_HEX;
    }

    int facility = (hex_char_to_int(compact_hex[0]) << 4)
                 |  hex_char_to_int(compact_hex[1]);
    int number   = (hex_char_to_int(compact_hex[2]) << 12)
                 | (hex_char_to_int(compact_hex[3]) << 8)
                 | (hex_char_to_int(compact_hex[4]) << 4)
                 |  hex_char_to_int(compact_hex[5]);

    uint8_t card[WIEGAND_CARD_BYTES];
    if (wiegand_encode_fields(facility, number, card) != 0)
        return WIEGAND_ERR_INVALID_ARG;

    char *hex = bytes_to_hex(card, WIEGAND_CARD_BYTES);
    if (hex == NULL) return WIEGAND_ERR_OOM;
    memcpy(out, hex, WIEGAND_CARD_HEX_LEN + 1);
    free(hex);
    return WIEGAND_OK;
}

char *wiegand_to_bits(const uint8_t *bytes, int n_bytes) {
    if (bytes == NULL || n_bytes <= 0) return NULL;
    if ((size_t)n_bytes > SIZE_MAX / 8) return NULL;

    size_t total = (size_t)n_bytes * 8;
    char *bits = malloc(total);
    if (bits == NULL) return NULL;

    for (int byte_idx = 0, bit_idx = 0; byte_idx < n_bytes; byte_idx++) {
        for (int bit = 7; bit >= 0; bit--) {
            bits[bit_idx++] = (char)((bytes[byte_idx] >> bit) & 1);
        }
    }
    return bits;
}