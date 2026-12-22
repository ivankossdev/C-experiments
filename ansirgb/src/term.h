#ifndef TERM_H
#define TERM_H

#include <stddef.h>

#define TERM_DEFAULT_WIDTH 80
#define TERM_DEFAULT_HEIGHT 25

typedef enum {
    TERM_OK = 0,
    TERM_CLOSED = 1,
    TERM_ERROR = -1
} TermResult;

TermResult term_init(void);
void term_size(int *width, int *height);
TermResult term_write(const char *buf, size_t len);
TermResult term_clear(void);
void term_restore(void);

#endif
