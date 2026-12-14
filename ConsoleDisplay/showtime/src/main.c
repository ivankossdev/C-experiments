#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

#include "draw.h"
#include "layout.h"
#include "simvol_handler.h"

/* ANSI-последовательности управления терминалом (Linux) */
#define ANSI_ALT_SCREEN_ON "\033[?1049h"	/* альтернативный экран */
#define ANSI_ALT_SCREEN_OFF "\033[?1049l"	/* назад в обычный экран */
#define ANSI_CLEAR_AND_HOME "\033[2J\033[H" /* очистить + домой */
#define ANSI_HIDE_CURSOR "\033[?25l"		/* спрятать курсор */
#define ANSI_SHOW_CURSOR "\033[?25h"		/* показать курсор */
#define ANSI_RESTORE ANSI_SHOW_CURSOR ANSI_ALT_SCREEN_OFF /* вернуть терминал */

/* Выставляется обработчиком SIGWINCH. */
static volatile sig_atomic_t g_resize_pending;

/* 1, если текущий кадр влезает в окно и его можно рисовать. */
static int g_layout_ok;

/* tm_wday: 0 = воскресенье … 6 = суббота */
static const char *const WEEKDAYS[7] = {
	"SUNDAY", "MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY",
};

/* Рисует полный кадр: сверху дата, в центре время, снизу день недели. */
static void RenderClock(time_t mytime) {
	struct tm now_tm;
	char buf[32];
	int rows = FrameTextRows();

	InitFrame();

	if (mytime == (time_t) -1) {
		return;
	}
	if (localtime_r(&mytime, &now_tm) == NULL) {
		return;
	}

	/* Компактный шрифт 3×5 — только время, одной строкой. */
	if (IsSmallFont()) {
		if (strftime(buf, sizeof(buf), "%T", &now_tm) > 0) {
			StringBuilderCentered(buf, 0);
		}
		return;
	}

	/* Строка 0 (при трёх строках): дата YYYY-MM-DD */
	if (rows >= 3 && strftime(buf, sizeof(buf), "%Y-%m-%d", &now_tm) > 0) {
		StringBuilderCentered(buf, 0);
	}

	/* Время: средняя строка при трёх, верхняя в компактных режимах */
	if (strftime(buf, sizeof(buf), "%T", &now_tm) > 0) {
		StringBuilderCentered(buf, rows >= 3 ? 1 : 0);
	}

	/* День недели: нижняя строка при трёх, вторая при двух */
	if (rows >= 2) {
		StringBuilderCentered(WEEKDAYS[now_tm.tm_wday], rows >= 3 ? 2 : 1);
	}
}

/*
 * Спим до начала следующей целой секунды CLOCK_REALTIME.
 * TIMER_ABSTIME = ждём до абсолютной метки, а не «N секунд от сейчас»,
 * поэтому дрейф не накапливается. SIGWINCH (sa_flags = 0) прерывает сон,
 * чтобы ресайз обрабатывался сразу, не дожидаясь тика.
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
	} while (rc == EINTR && !g_resize_pending);
}

/* Восстановление терминала. Только async-signal-safe вызовы: write + _exit. */
static void on_terminate(int sig) {
	(void) sig;
	if (write(STDOUT_FILENO, ANSI_RESTORE, sizeof(ANSI_RESTORE) - 1) < 0) {
		/* проигнорировано: всё равно завершаемся */
	}
	_exit(EXIT_SUCCESS);
}

static void on_resize(int sig) {
	(void) sig;
	g_resize_pending = 1;
}

static void install_signal_handlers(void) {
	static const int TERMINATING[] = {SIGINT, SIGTERM, SIGHUP, SIGQUIT};
	struct sigaction sa;
	size_t i;

	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = on_terminate;
	if (sigemptyset(&sa.sa_mask) != 0) {
		return;
	}
	sa.sa_flags = 0;

	for (i = 0; i < sizeof(TERMINATING) / sizeof(TERMINATING[0]); i++) {
		if (sigaction(TERMINATING[i], &sa, NULL) != 0) {
			fprintf(stderr, "draw: sigaction(%d): %s\n", TERMINATING[i], strerror(errno));
		}
	}

	sa.sa_handler = on_resize;
	if (sigaction(SIGWINCH, &sa, NULL) != 0) {
		fprintf(stderr, "draw: sigaction(SIGWINCH): %s\n", strerror(errno));
	}
}

/* Возвращает 1, если размер окна удалось узнать. */
static int terminal_size(int *cols, int *rows) {
	struct winsize ws;

	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) != 0) {
		return 0;
	}
	*cols = ws.ws_col;
	*rows = ws.ws_row;
	return 1;
}

/*
 * Подбирает кадр под окно и центрирует его. Если окно меньше минимума,
 * очищает экран и показывает подсказку — кадр не рисуется, пока окно
 * не увеличат (ресайз придёт через SIGWINCH).
 */
static void apply_layout(void) {
	int cols = BASE_W;
	int rows = BASE_H;
	int scale = 1;
	int text_rows = TEXT_ROWS_MAX;
	int small = 0;
	int frame_w, frame_h, left, top;

	if (!terminal_size(&cols, &rows)) {
		cols = BASE_W;
		rows = BASE_H;
	}

	if (!LayoutPick(cols, rows, &scale, &text_rows, &small)) {
		fputs(ANSI_CLEAR_AND_HOME, stdout);
		/* Две строки — чтобы подсказка влезала и в узкое окно. */
		printf("draw: нужно окно не меньше %dx%d\n", LayoutMinWidth(1, 1, 1),
			   LayoutMinHeight(1, 1, 1));
		printf("      сейчас %dx%d\n", cols, rows);
		fflush(stdout);
		g_layout_ok = 0;
		return;
	}

	frame_w = cols < BASE_W * scale ? cols : BASE_W * scale;
	frame_h = rows < BASE_H * scale ? rows : BASE_H * scale;
	left = (cols - frame_w) / 2;
	top = (rows - frame_h) / 2;

	SetFrame(frame_w, frame_h, left, top, scale, text_rows);
	SetSmallFont(small);
	InitFrame();
	fputs(ANSI_CLEAR_AND_HOME, stdout);
	g_layout_ok = 1;
}

int main(void) {
	if (!isatty(STDOUT_FILENO)) {
		fprintf(stderr, "draw: нужен терминал (stdout не tty)\n");
		return EXIT_FAILURE;
	}

	install_signal_handlers();

	fputs(ANSI_ALT_SCREEN_ON ANSI_HIDE_CURSOR, stdout);
	fflush(stdout);

	g_resize_pending = 1;
	for (;;) {
		if (g_resize_pending) {
			g_resize_pending = 0;
			apply_layout();
		}

		if (g_layout_ok) {
			RenderClock(time(NULL));
			DrawObj();
			fflush(stdout);
		}

		/* Если ресайз пришёл до сна — не ждём тика, пересоберём кадр сразу. */
		if (!g_resize_pending) {
			sleep_until_next_second();
		}
	}

	return EXIT_SUCCESS; /* недостижимо */
}
