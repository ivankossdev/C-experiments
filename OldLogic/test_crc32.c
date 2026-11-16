#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "crc32.h"

static int check(const char *name, uint32_t got, uint32_t want)
{
    if (got != want) {
        printf("FAIL %-25s got=0x%08X want=0x%08X\n", name, got, want);
        return 1;
    }
    printf("OK   %-25s 0x%08X\n", name, got);
    return 0;
}

int main(void)
{
    int fails = 0;

    /* Из исходного test(): тот же ожидаемый результат. */
    const char *s = "The quick brown fox jumps over the lazy dog";
    fails += check("quick brown fox", crc32((const uint8_t *)s, strlen(s)), 0x414FA339u);

    /* Стандартные проверочные векторы CRC-32/ISO-HDLC. */
    fails += check("empty",        crc32(NULL, 0),                                 0x00000000u);
    fails += check("\"123456789\"", crc32((const uint8_t *)"123456789", 9),        0xCBF43926u);

    /* Счёт по частям должен давать тот же результат. */
    uint32_t part = 0xFFFFFFFFu;
    part = crc32_update(part, (const uint8_t *)"The quick brown fox ", 20);
    part = crc32_update(part, (const uint8_t *)"jumps over the lazy dog", 23);
    part ^= 0xFFFFFFFFu;
    fails += check("split update", part, 0x414FA339u);

    return fails ? 1 : 0;
}