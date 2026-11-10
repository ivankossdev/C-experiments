#include <stdbool.h>
#include <stdio.h>

#include "draw.h"
#include "simvol_handler.h"

/* ANSI-последовательности управления терминалом (Linux) */
#define ANSI_CLEAR "\033[2J\033[H"
#define ANSI_HIDE_CURSOR "\033[?25l"
#define ANSI_SHOW_CURSOR "\033[?25h"

static void clear_screen(void) {
    fputs(ANSI_CLEAR, stdout);
    fflush(stdout);
}

int main(void) {
    clear_screen();
    fputs(ANSI_HIDE_CURSOR, stdout);
    fflush(stdout);

    InitFrame(yR, xR);

    /* 1. Печатная машинка: 45 символов = 3 строки × 15 */
    StringBuilderTypewriter(":- 01234567890.:- 01234567890.:- 01234567890.", true);

    /* 2. Три волны заливки */
    SlowFilling('+');
    SlowFilling('-');
    SlowFilling(' ');

    fputs(ANSI_SHOW_CURSOR, stdout);
    fflush(stdout);
    clear_screen();
    printf("Done\n");

    return 0;
}