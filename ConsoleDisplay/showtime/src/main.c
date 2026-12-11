#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

#include "draw.h"
#include "simvol_handler.h"

/* ANSI-последовательности управления терминалом (Linux) */
#define ANSI_ALT_SCREEN_ON "\033[?1049h"	/* альтернативный экран */
#define ANSI_ALT_SCREEN_OFF "\033[?1049l"	/* назад в обычный экран */
#define ANSI_HOME "\033[H"					/* курсор в 0,0 */
#define ANSI_CLEAR_AND_HOME "\033[2J\033[H" /* очистить + домой */
#define ANSI_HIDE_CURSOR "\033[?25l"		/* спрятать курсор */
#define ANSI_SHOW_CURSOR "\033[?25h"		/* показать курсор */
#define ANSI_RESTORE ANSI_SHOW_CURSOR ANSI_ALT_SCREEN_OFF /* вернуть терминал */

/* tm_wday: 0 = воскресенье … 6 = суббота */
static const char *const WEEKDAYS[7] = {
	"SUNDAY", "MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY",
};

/* Рисует полный кадр: сверху дата, в центре время, снизу день недели. */
static void RenderClock(time_t mytime) {
	struct tm now_tm;
	char buf[32];

	if (localtime_r(&mytime, &now_tm) == NULL) {
		return;
	}

	/* Чистый кадр с рамкой — чтобы старая надпись не оставляла «хвостов»,
	   если новая строка короче (например, FRIDAY → SATURDAY). */
	InitFrame();

	/* Строка 0: дата YYYY-MM-DD */
	if (strftime(buf, sizeof(buf), "%Y-%m-%d", &now_tm) > 0) {
		StringBuilderCentered(buf, 0);
	}

	/* Строка 1: время HH:MM:SS */
	if (strftime(buf, sizeof(buf), "%T", &now_tm) > 0) {
		StringBuilderCentered(buf, 1);
	}

	/* Строка 2: день недели */
	StringBuilderCentered(WEEKDAYS[now_tm.tm_wday], 2);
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
	(void) sig;
	if (write(STDOUT_FILENO, ANSI_RESTORE, sizeof(ANSI_RESTORE) - 1) < 0) {
		/* проигнорировано: всё равно завершаемся */
	}
	_exit(EXIT_SUCCESS);
}

static void install_signal_handlers(void) {
	static const int SIGNALS[] = {SIGINT, SIGTERM, SIGHUP, SIGQUIT};
	struct sigaction sa = {0};
	size_t i;

	sa.sa_handler = on_signal;
	if (sigemptyset(&sa.sa_mask) != 0) {
		return;
	}
	sa.sa_flags = 0;

	for (i = 0; i < sizeof(SIGNALS) / sizeof(SIGNALS[0]); i++) {
		if (sigaction(SIGNALS[i], &sa, NULL) != 0) {
			fprintf(stderr, "draw: sigaction(%d): %s\n", SIGNALS[i], strerror(errno));
		}
	}
}

/* Кадр должен влезать в окно целиком, иначе терминал перенесёт строки. */
static int terminal_fits(void) {
	struct winsize ws;

	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) != 0) {
		return 1; /* размер неизвестен (например, stdout — файл) */
	}
	if (ws.ws_col < xR || ws.ws_row < yR) {
		fprintf(stderr, "draw: нужно окно не меньше %dx%d, сейчас %ux%u\n", xR, yR,
				(unsigned) ws.ws_col, (unsigned) ws.ws_row);
		return 0;
	}
	return 1;
}

int main(void) {
	if (!terminal_fits()) {
		return EXIT_FAILURE;
	}

	install_signal_handlers();

	fputs(ANSI_ALT_SCREEN_ON ANSI_CLEAR_AND_HOME ANSI_HIDE_CURSOR, stdout);
	fflush(stdout);

	for (;;) {
		time_t now = time(NULL);

		fputs(ANSI_HOME, stdout);
		if (now != (time_t) -1) {
			RenderClock(now);
		}
		DrawObj();
		fflush(stdout);
		sleep_until_next_second();
	}

	return EXIT_SUCCESS; /* недостижимо */
}
