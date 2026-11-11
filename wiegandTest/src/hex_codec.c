#include "hex_codec.h"
#include <stdlib.h>
#include <string.h>

int hex_char_to_int(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

int hex_to_bytes(const char *hex, size_t expected_len, uint8_t *out) {
    if (hex == NULL || out == NULL) return -1;
    if (expected_len % 2 != 0) return -1;

    const char *nul = memchr(hex, '\0', expected_len + 1);
    if (nul == NULL || (size_t)(nul - hex) != expected_len) return -1;

    for (size_t i = 0; i < expected_len; i++) {
        if (hex_char_to_int(hex[i]) < 0) return -1;
    }

    for (size_t i = 0; i < expected_len / 2; i++) {
        int hi = hex_char_to_int(hex[i * 2]);
        int lo = hex_char_to_int(hex[i * 2 + 1]);
        out[i] = (uint8_t)((hi << 4) | lo);
    }
    return 0;
}

char *bytes_to_hex(const uint8_t *bytes, size_t n) {
    if (bytes == NULL) return NULL;
    if (n > (SIZE_MAX - 1) / 2) return NULL;

    char *hex = malloc(n * 2 + 1);
    if (hex == NULL) return NULL;

    static const char digits[] = "0123456789ABCDEF";
    for (size_t i = 0; i < n; i++) {
        hex[i * 2]     = digits[(bytes[i] >> 4) & 0x0F];
        hex[i * 2 + 1] = digits[ bytes[i]       & 0x0F];
    }
    hex[n * 2] = '\0';
    return hex;
}