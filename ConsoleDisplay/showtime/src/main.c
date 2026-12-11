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

/* Сколько символов в самой длинной строке для данного числа строк кадра. */
static int widest_chars(int text_rows) {
	if (text_rows >= 3) {
		return 10; /* «YYYY-MM-DD» */
	}
	if (text_rows == 2) {
		return 9; /* самый длинный день недели — WEDNESDAY */
	}
	return 8; /* «HH:MM:SS» */
}

/* Минимальный кадр: две рамки, по одному пробелу от них и текст. */
static int min_frame_w(int scale, int text_rows) {
	return 2 + 2 + scale * (widest_chars(text_rows) * 6 - 1);
}

static int min_frame_h(int scale, int text_rows) {
	return 2 + text_rows * 7 * scale;
}

/*
 * Выбирает наибольший масштаб и максимальное число строк, которые влезают
 * в окно. Зум 2× включаем только для полной раскладки из трёх строк,
 * иначе на узком окне получился бы обрезанный крупный циферблат.
 */
static int pick_layout(int cols, int rows, int *scale, int *text_rows) {
	int s, r;

	for (s = MAX_SCALE; s >= 1; s--) {
		for (r = TEXT_ROWS_MAX; r >= 1; r--) {
			if (s > 1 && r < TEXT_ROWS_MAX) {
				continue;
			}
			if (cols >= min_frame_w(s, r) && rows >= min_frame_h(s, r)) {
				*scale = s;
				*text_rows = r;
				return 1;
			}
		}
	}
	return 0;
}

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
	struct sigaction sa = {0};
	size_t i;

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
	int frame_w, frame_h, left, top;

	if (!terminal_size(&cols, &rows)) {
		cols = BASE_W;
		rows = BASE_H;
	}

	if (!pick_layout(cols, rows, &scale, &text_rows)) {
		fputs(ANSI_CLEAR_AND_HOME, stdout);
		/* Две строки — чтобы подсказка влезала и в узкое окно. */
		printf("draw: нужно окно не меньше %dx%d\n", min_frame_w(1, 1), min_frame_h(1, 1));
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
