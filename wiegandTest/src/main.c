#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "conv.h"

#define LEN_ARRAY 3

static const char *rawCodeCards[LEN_ARRAY] = {
    "1A0000000000000002363647",
    "1A00000000000000005295B2",
    "1A0000000000000000045873"
};

static const char *compactCodes[LEN_ARRAY] = {
    "1B1B23",
    "294AD9",
    "022C39"
};

/* Очистка экрана.
 * NOTE: system() — потенциальный security concern (shell injection),
 *       но для учебного проекта с фиксированной командой приемлемо.
 *       В продакшене — использовать ANSI escape "\033[2J\033[H" вместо system(). */
static void clear_screen(void) {
#ifdef _WIN32
    if (system("cls") != 0) { /* очистка не удалась — не критично */ }
#else
    printf("\033[2J\033[H");
    fflush(stdout);
#endif
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    clear_screen();

    printf("=== Forward: full -> compact ===\n");
    for (int i = 0; i < LEN_ARRAY; i++) {
        if (transformation(rawCodeCards[i]) != 0) {
            fprintf(stderr, "main: card %d failed\n", i);
        }
    }

    printf("=== Reverse: compact -> full ===\n");
    for (int i = 0; i < LEN_ARRAY; i++) {
        char *full = compactToFullHex(compactCodes[i]);
        if (full == NULL) {
            fprintf(stderr, "main: reverse card %d failed\n", i);
            continue;
        }
        printf("%s -> %s", compactCodes[i], full);
        if (strcmp(full, rawCodeCards[i]) == 0) {
            printf("  [OK]");
        } else {
            printf("  [MISMATCH: expected %s]", rawCodeCards[i]);
        }
        printf("\n");
        free(full);
    }

    return 0;
}