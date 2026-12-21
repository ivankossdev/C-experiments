#include "terminal.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

volatile sig_atomic_t g_stop_requested = 0;
volatile sig_atomic_t g_resize_requested = 0;
volatile sig_atomic_t g_suspend_requested = 0;

static int terminal_entered = 0;

static const char EnterSequence[] = "\033[?1049h\033[?25l\033[2J\033[H";
static const char LeaveSequence[] = "\033[?25h\033[?1049l";
static const char ClearSequence[] = "\033[2J\033[H";

static void WriteAll(const char *data, size_t length) {
    while (length > 0) {
        ssize_t written = write(STDOUT_FILENO, data, length);

        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }
            return;
        }
        data += written;
        length -= (size_t) written;
    }
}

static void OnTerminate(int signal_number) {
    (void) signal_number;
    g_stop_requested = 1;
}

static void OnResize(int signal_number) {
    (void) signal_number;
    g_resize_requested = 1;
}

static void OnSuspend(int signal_number) {
    (void) signal_number;
    g_suspend_requested = 1;
}

int TerminalInstallSignals(void) {
    static const int terminating[] = {SIGINT, SIGTERM, SIGHUP, SIGQUIT};
    struct sigaction action;
    size_t i;

    memset(&action, 0, sizeof action);
    if (sigemptyset(&action.sa_mask) != 0) {
        return -1;
    }
    action.sa_flags = 0;

    action.sa_handler = OnTerminate;
    for (i = 0; i < sizeof terminating / sizeof terminating[0]; i++) {
        if (sigaction(terminating[i], &action, NULL) != 0) {
            return -1;
        }
    }

    action.sa_handler = OnResize;
    if (sigaction(SIGWINCH, &action, NULL) != 0) {
        return -1;
    }

    action.sa_handler = OnSuspend;
    if (sigaction(SIGTSTP, &action, NULL) != 0) {
        return -1;
    }

    return 0;
}

void TerminalEnter(void) {
    (void) fflush(stdout);
    WriteAll(EnterSequence, sizeof EnterSequence - 1);
    terminal_entered = 1;
}

void TerminalLeave(void) {
    if (!terminal_entered) {
        return;
    }
    (void) fflush(stdout);
    WriteAll(LeaveSequence, sizeof LeaveSequence - 1);
    terminal_entered = 0;
}

void TerminalClear(void) {
    (void) fflush(stdout);
    WriteAll(ClearSequence, sizeof ClearSequence - 1);
}

int TerminalSize(int *cols, int *rows) {
    struct winsize ws;

    if (cols == NULL || rows == NULL) {
        return 0;
    }
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) != 0 || ws.ws_col == 0 ||
        ws.ws_row == 0) {
        *cols = 80;
        *rows = 24;
        return 0;
    }
    *cols = (int) ws.ws_col;
    *rows = (int) ws.ws_row;
    return 1;
}
