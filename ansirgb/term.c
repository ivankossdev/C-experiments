#include "term.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define CLEAR_SEQ   "\033[2J"
#define HIDE_CURSOR "\033[?25l"
#define RESTORE_SEQ "\033[0m\033[?25h"

static int write_all(const char *buf, size_t len) {
    while (len > 0) {
        ssize_t n = write(STDOUT_FILENO, buf, len);
        if (n < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (n == 0) {
            errno = EIO;
            return -1;
        }
        buf += n;
        len -= (size_t)n;
    }
    return 0;
}

void term_restore(void) {
    (void)write_all(RESTORE_SEQ, sizeof(RESTORE_SEQ) - 1);
}

TermResult term_write(const char *buf, size_t len) {
    if (write_all(buf, len) == 0)
        return TERM_OK;
    if (errno == EPIPE)
        return TERM_CLOSED;
    perror("write stdout");
    return TERM_ERROR;
}

TermResult term_clear(void) {
    return term_write(CLEAR_SEQ, sizeof(CLEAR_SEQ) - 1);
}

TermResult term_init(void) {
    if (!isatty(STDOUT_FILENO))
        return TERM_OK;
    if (atexit(term_restore) != 0) {
        perror("atexit");
        return TERM_ERROR;
    }
    return term_write(HIDE_CURSOR, sizeof(HIDE_CURSOR) - 1);
}

void term_size(int *width, int *height) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 &&
        ws.ws_col > 0 && ws.ws_row > 0) {
        *width = ws.ws_col;
        *height = ws.ws_row;
        return;
    }
    *width = TERM_DEFAULT_WIDTH;
    *height = TERM_DEFAULT_HEIGHT;
}
