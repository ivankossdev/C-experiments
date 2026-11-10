#include <stdio.h>
#include <stdlib.h>
#include "conv.h"

#define LEN_ARRAY 3

static const char *rawCodeCards[LEN_ARRAY] = {
    "1A0000000000000002363647",
    "1A00000000000000005295B2",
    "1A0000000000000000045873"
};

/* Очистка экрана.
 * NOTE: system() — потенциальный security concern (shell injection),
 *       но для учебного проекта с фиксированной командой приемлемо.
 *       В продакшене — использовать ANSI escape "\033[2J\033[H" вместо system(). */
static void clear_screen(void) {
#ifdef _WIN32
    /* На Windows без system("cls") не обойтись (ANSI есть только в Win10+ с VT). */
    if (system("cls") != 0) { /* очистка не удалась — не критично */ }
#else
    /* ANSI escape: очистить экран + курсор в левый верхний угол.
     * Без system() — нет shell injection, нет fork(). */
    printf("\033[2J\033[H");
    fflush(stdout);
#endif
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    clear_screen();

    for (int i = 0; i < LEN_ARRAY; i++) {
        if (transformation(rawCodeCards[i]) != 0) {
            fprintf(stderr, "main: card %d failed\n", i);
        }
    }

    return 0;
}