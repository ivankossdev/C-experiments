#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>
#include "draw.h"
#include "simvol_handler.h"

/* ANSI-последовательности управления терминалом (Linux) */
#define ANSI_HOME           "\033[H"                  /* курсор в 0,0 */
#define ANSI_CLEAR_AND_HOME "\033[2J\033[H"           /* очистить + домой */
#define ANSI_HIDE_CURSOR    "\033[?25l"               /* спрятать курсор */
#define ANSI_RESTORE        "\033[?25h\033[2J\033[H"  /* показать + очистить */

void ShowTime(time_t mytime){
    struct tm *now = localtime(&mytime);
    char str[20];
    strftime(str, sizeof(str), "%T", now);
    StringBuilder(str, 4, 1);
}

/* Восстановление терминала. Только async-signal-safe вызовы: write + _exit. */
static void on_signal(int sig){
    (void)sig;
    if (write(STDOUT_FILENO, ANSI_RESTORE, sizeof(ANSI_RESTORE) - 1) < 0) {
        /* проигнорировано: всё равно завершаемся */
    }
    _exit(EXIT_SUCCESS);
}

static void install_signal_handlers(void){
    struct sigaction sa = {0};
    sa.sa_handler = on_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT,  &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
}

int main(void) {
    install_signal_handlers();

    /* прячем курсор, чистим экран, ставим курсор в 0,0 */
    fputs(ANSI_HIDE_CURSOR ANSI_CLEAR_AND_HOME, stdout);
    fflush(stdout);

    InitFrame(yR, xR);

    for(;;){
        fputs(ANSI_HOME, stdout);  /* курсор в 0,0 — перерисовываем поверх */
        ShowTime(time(NULL));
        DrawObj();
        fflush(stdout);
        sleep(1);
    }

    return EXIT_SUCCESS; /* недостижимо */
}