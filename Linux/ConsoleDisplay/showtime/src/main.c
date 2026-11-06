#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "draw.h"
#include "simvol_handler.h"

/* ANSI-последовательности управления терминалом (Linux) */
#define ANSI_HOME "\033[H"                     /* курсор в 0,0 */
#define ANSI_CLEAR_AND_HOME "\033[2J\033[H"    /* очистить + домой */
#define ANSI_HIDE_CURSOR "\033[?25l"           /* спрятать курсор */
#define ANSI_RESTORE "\033[?25h\033[2J\033[H"  /* показать + очистить */

/* tm_wday: 0 = воскресенье … 6 = суббота */
static const char *const WEEKDAYS[7] = {
    "SUNDAY", "MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY",
};

/* Рисует полный кадр: сверху дата, в центре время, снизу день недели. */
static void RenderClock(time_t mytime) {
    struct tm *now = localtime(&mytime);
    char buf[32];

    /* Чистый кадр с рамкой — чтобы старая надпись не оставляла «хвостов»,
       если новая строка короче (например, FRIDAY → SATURDAY). */
    InitFrame(yR, xR);

    /* Строка 0: дата YYYY-MM-DD */
    strftime(buf, sizeof(buf), "%Y-%m-%d", now);
    StringBuilderCentered(buf, 0);

    /* Строка 1: время HH:MM:SS */
    strftime(buf, sizeof(buf), "%T", now);
    StringBuilderCentered(buf, 1);

    /* Строка 2: день недели */
    StringBuilderCentered(WEEKDAYS[now->tm_wday], 2);
}

/*
 * Спим до начала следующей целой секунды CLOCK_REALTIME.
 * TIMER_ABSTIME = ждём до абсолютной метки, а не «N секунд от сейчас»,
 * поэтому дрейф не накапливается.
 */
static void sleep_until_next_second(void) {
    struct timespec next;
    int rc;

    if (clock_gettime(CLOCK_REALTIME, &next) != 0) {
        sleep(1);
        return;
    }
    next.tv_sec += 1;
    next.tv_nsec = 0;

    do {
        rc = clock_nanosleep(CLOCK_REALTIME, TIMER_ABSTIME, &next, NULL);
    } while (rc == EINTR);
}

/* Восстановление терминала. Только async-signal-safe вызовы: write + _exit. */
static void on_signal(int sig) {
    (void)sig;
    if (write(STDOUT_FILENO, ANSI_RESTORE, sizeof(ANSI_RESTORE) - 1) < 0) {
        /* проигнорировано: всё равно завершаемся */
    }
    _exit(EXIT_SUCCESS);
}

static void install_signal_handlers(void) {
    struct sigaction sa = {0};
    sa.sa_handler = on_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
}

int main(void) {
    install_signal_handlers();

    fputs(ANSI_HIDE_CURSOR ANSI_CLEAR_AND_HOME, stdout);
    fflush(stdout);

    InitFrame(yR, xR);

    for (;;) {
        fputs(ANSI_HOME, stdout);
        RenderClock(time(NULL));
        DrawObj();
        fflush(stdout);
        sleep_until_next_second();
    }

    return EXIT_SUCCESS; /* недостижимо */
}