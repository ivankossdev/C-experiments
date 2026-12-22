#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

#define DEFAULT_WIDTH 80
#define DEFAULT_HEIGHT 25
#define MIN_WIDTH 2
#define MIN_HEIGHT 2
#define FPS 30

#define CLEAR_SEQ   "\033[2J"
#define HOME_SEQ    "\033[H"
#define RESET_BG    "\033[49m"
#define HIDE_CURSOR "\033[?25l"
#define RESTORE_SEQ "\033[0m\033[?25h"

const char* palette[256] = {
#define ANSIRGB(R,G,B) "\033[48;2;" #R ";"  #G ";" #B "m "
    ANSIRGB(  0,  0,   0), ANSIRGB(  0,   4,  4), ANSIRGB(  0,  16, 20), ANSIRGB(  0,  28,  36),
    ANSIRGB(  0,  32, 44), ANSIRGB(  0,  36, 48), ANSIRGB( 60,  24, 32), ANSIRGB(100,  16,  16),
    ANSIRGB(132,  12, 12), ANSIRGB(160,   8,  8), ANSIRGB(192,   8,  8), ANSIRGB(220,   4,   4),
    ANSIRGB(252,   0,  0), ANSIRGB(252,   0,  0), ANSIRGB(252,  12,  0), ANSIRGB(252,  28,   0),
    ANSIRGB(252,  40,  0), ANSIRGB(252,  52,  0), ANSIRGB(252,  64,  0), ANSIRGB(252,  80,   0),
    ANSIRGB(252,  92,  0), ANSIRGB(252, 104,  0), ANSIRGB(252, 116,  0), ANSIRGB(252, 132,   0),
    ANSIRGB(252, 144,  0), ANSIRGB(252, 156,  0), ANSIRGB(252, 156,  0), ANSIRGB(252, 160,   0),
    ANSIRGB(252, 160,  0), ANSIRGB(252, 164,  0), ANSIRGB(252, 168,  0), ANSIRGB(252, 168,   0),
    ANSIRGB(252, 172,  0), ANSIRGB(252, 176,  0), ANSIRGB(252, 176,  0), ANSIRGB(252, 180,   0),
    ANSIRGB(252, 180,  0), ANSIRGB(252, 184,  0), ANSIRGB(252, 188,  0), ANSIRGB(252, 188,   0),
    ANSIRGB(252, 192,  0), ANSIRGB(252, 196,  0), ANSIRGB(252, 196,  0), ANSIRGB(252, 200,   0),
    ANSIRGB(252, 204,  0), ANSIRGB(252, 204,  0), ANSIRGB(252, 208,  0), ANSIRGB(252, 212,   0),
    ANSIRGB(252, 212,  0), ANSIRGB(252, 216,  0), ANSIRGB(252, 220,  0), ANSIRGB(252, 220,   0),
    ANSIRGB(252, 224,  0), ANSIRGB(252, 228,  0), ANSIRGB(252, 228,  0), ANSIRGB(252, 232,   0),
    ANSIRGB(252, 232,  0), ANSIRGB(252, 236,  0), ANSIRGB(252, 240,  0), ANSIRGB(252, 240,   0),
    ANSIRGB(252, 244,  0), ANSIRGB(252, 248,  0), ANSIRGB(252, 248,  0), ANSIRGB(252, 252,   0),
#define W ANSIRGB(252,252,252)
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W
#undef W
#undef ANSIRGB
};

static volatile sig_atomic_t stop_requested;
static volatile sig_atomic_t resize_requested;

void line_blur(unsigned char *fire, int offset, int step, int nsteps) {
    uint8_t circ[3] = {0, fire[offset], fire[offset+step]};
    uint8_t beg = 1;
    for (int i=0; i<nsteps; i++) {
        fire[offset] = (circ[0]+circ[1]+circ[2])/3;
        circ[(beg+++2)%3] = i+2<nsteps ? fire[offset+2*step] : 0;
        offset += step;
    }
}

typedef struct {
    uint64_t state;
} Rng;

static void rng_seed(Rng *rng, uint64_t seed) {
    rng->state = seed;
}

static uint64_t rng_next(Rng *rng) {
    uint64_t z = (rng->state += UINT64_C(0x9E3779B97F4A7C15));
    z = (z ^ (z >> 30)) * UINT64_C(0xBF58476D1CE4E5B9);
    z = (z ^ (z >> 27)) * UINT64_C(0x94D049BB133111EB);
    return z ^ (z >> 31);
}

static int parse_seed(const char *text, uint64_t *seed) {
    if (text == NULL || *text == '\0')
        return -1;
    for (const char *p = text; *p != '\0'; p++) {
        if (*p < '0' || *p > '9')
            return -1;
    }
    errno = 0;
    char *end = NULL;
    unsigned long long value = strtoull(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0')
        return -1;
    *seed = (uint64_t)value;
    return 0;
}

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

static void handle_stop(int signo) {
    (void)signo;
    stop_requested = 1;
}

static void handle_resize(int signo) {
    (void)signo;
    resize_requested = 1;
}

static int install_signal_handlers(void) {
    struct sigaction action;
    memset(&action, 0, sizeof action);
    sigemptyset(&action.sa_mask);
    action.sa_handler = handle_stop;
    if (sigaction(SIGINT, &action, NULL) < 0)
        return -1;
    if (sigaction(SIGTERM, &action, NULL) < 0)
        return -1;

    action.sa_handler = handle_resize;
    if (sigaction(SIGWINCH, &action, NULL) < 0)
        return -1;

    struct sigaction ignore;
    memset(&ignore, 0, sizeof ignore);
    sigemptyset(&ignore.sa_mask);
    ignore.sa_handler = SIG_IGN;
    if (sigaction(SIGPIPE, &ignore, NULL) < 0)
        return -1;

    return 0;
}

static void restore_terminal(void) {
    (void)write_all(RESTORE_SEQ, sizeof(RESTORE_SEQ) - 1);
}

static int get_terminal_size(int *width, int *height) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 &&
        ws.ws_col > 0 && ws.ws_row > 0) {
        *width = ws.ws_col;
        *height = ws.ws_row;
        return 1;
    }
    *width = DEFAULT_WIDTH;
    *height = DEFAULT_HEIGHT;
    return 0;
}

static struct timespec timespec_add(const struct timespec *a,
                                    const struct timespec *b) {
    struct timespec result;
    result.tv_sec = a->tv_sec + b->tv_sec;
    result.tv_nsec = a->tv_nsec + b->tv_nsec;
    if (result.tv_nsec >= 1000000000L) {
        result.tv_sec++;
        result.tv_nsec -= 1000000000L;
    }
    return result;
}

static int timespec_cmp(const struct timespec *a, const struct timespec *b) {
    if (a->tv_sec != b->tv_sec)
        return a->tv_sec < b->tv_sec ? -1 : 1;
    if (a->tv_nsec != b->tv_nsec)
        return a->tv_nsec < b->tv_nsec ? -1 : 1;
    return 0;
}

typedef struct {
    int width;
    int height;
    unsigned char *cells;
    char *frame;
    size_t frame_cap;
} Board;

static size_t frame_capacity(int width, int height, size_t max_cell_len) {
    if (width <= 0 || height <= 0 || max_cell_len == 0)
        return 0;
    const size_t overhead = (sizeof(HOME_SEQ) - 1)
                          + (size_t)height * (sizeof(RESET_BG) - 1)
                          + (size_t)(height - 1) * 2;
    if ((size_t)width > SIZE_MAX / (size_t)height)
        return 0;
    size_t cells = (size_t)width * (size_t)height;
    if (cells > (SIZE_MAX - overhead) / max_cell_len)
        return 0;
    return overhead + cells * max_cell_len;
}

static int board_alloc(Board *board, int width, int height, size_t max_cell_len) {
    Board next = {0};
    next.width = width;
    next.height = height;
    next.frame_cap = frame_capacity(width, height, max_cell_len);
    if (next.frame_cap == 0) {
        errno = ENOMEM;
        return -1;
    }
    next.cells = calloc((size_t)width * (size_t)height, sizeof *next.cells);
    if (next.cells == NULL)
        return -1;
    next.frame = malloc(next.frame_cap);
    if (next.frame == NULL) {
        free(next.cells);
        return -1;
    }
    *board = next;
    return 0;
}

static void board_free(Board *board) {
    free(board->cells);
    free(board->frame);
    board->cells = NULL;
    board->frame = NULL;
}

static int board_resize(Board *board, int width, int height, size_t max_cell_len) {
    Board next;
    if (board_alloc(&next, width, height, max_cell_len) != 0)
        return -1;
    int copy_width = board->width < width ? board->width : width;
    int copy_height = board->height < height ? board->height : height;
    for (int j = 0; j < copy_height; j++) {
        memcpy(next.cells + (size_t)j * (size_t)width,
               board->cells + (size_t)j * (size_t)board->width,
               (size_t)copy_width);
    }
    board_free(board);
    *board = next;
    return 0;
}

int main(int argc, char **argv) {
    uint64_t seed = 0;
    int have_seed = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--seed") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "usage: %s [--seed N]\n", argv[0]);
                return 2;
            }
            if (parse_seed(argv[i + 1], &seed) != 0) {
                fprintf(stderr, "ansirgb: invalid seed \"%s\"\n", argv[i + 1]);
                return 2;
            }
            have_seed = 1;
            i++;
        } else {
            fprintf(stderr, "usage: %s [--seed N]\n", argv[0]);
            return 2;
        }
    }

    if (!have_seed) {
        const char *env_seed = getenv("ANSIRGB_SEED");
        if (env_seed != NULL) {
            if (parse_seed(env_seed, &seed) != 0) {
                fprintf(stderr, "ansirgb: invalid ANSIRGB_SEED \"%s\"\n", env_seed);
                return 2;
            }
            have_seed = 1;
        }
    }

    if (!have_seed)
        seed = (uint64_t)time(NULL) ^ ((uint64_t)getpid() << 32);

    Rng rng;
    rng_seed(&rng, seed);

    size_t cell_len[256];
    size_t max_cell_len = 0;
    for (int k = 0; k < 256; k++) {
        cell_len[k] = strlen(palette[k]);
        if (cell_len[k] > max_cell_len)
            max_cell_len = cell_len[k];
    }

    if (install_signal_handlers() != 0) {
        perror("sigaction");
        return 1;
    }

    int width, height;
    get_terminal_size(&width, &height);
    if (width < MIN_WIDTH || height < MIN_HEIGHT) {
        fprintf(stderr, "ansirgb: terminal too small (%dx%d), need at least %dx%d\n",
                width, height, MIN_WIDTH, MIN_HEIGHT);
        return 1;
    }

    Board board;
    if (board_alloc(&board, width, height, max_cell_len) != 0) {
        perror("malloc");
        return 1;
    }

    if (isatty(STDOUT_FILENO)) {
        if (atexit(restore_terminal) != 0) {
            perror("atexit");
            board_free(&board);
            return 1;
        }
        if (write_all(HIDE_CURSOR, sizeof(HIDE_CURSOR) - 1) < 0) {
            int err = errno;
            if (err != EPIPE)
                perror("write stdout");
            board_free(&board);
            return err == EPIPE ? 0 : 1;
        }
    }

    if (write_all(CLEAR_SEQ, sizeof(CLEAR_SEQ) - 1) < 0) {
        int err = errno;
        if (err != EPIPE)
            perror("write stdout");
        board_free(&board);
        return err == EPIPE ? 0 : 1;
    }

    struct timespec next_frame;
    if (clock_gettime(CLOCK_MONOTONIC, &next_frame) != 0) {
        perror("clock_gettime");
        board_free(&board);
        return 1;
    }
    const struct timespec frame_period = {0, 1000000000L / FPS};

    int exit_status = 0;
    while (!stop_requested) {
        if (resize_requested) {
            resize_requested = 0;
            int new_width, new_height;
            get_terminal_size(&new_width, &new_height);
            if (new_width < MIN_WIDTH || new_height < MIN_HEIGHT) {
                fprintf(stderr,
                        "ansirgb: terminal too small (%dx%d), need at least %dx%d\n",
                        new_width, new_height, MIN_WIDTH, MIN_HEIGHT);
                exit_status = 1;
                break;
            }
            if (new_width != board.width || new_height != board.height) {
                if (board_resize(&board, new_width, new_height, max_cell_len) != 0) {
                    perror("malloc");
                    exit_status = 1;
                    break;
                }
                if (write_all(CLEAR_SEQ, sizeof(CLEAR_SEQ) - 1) < 0) {
                    int err = errno;
                    if (err != EPIPE)
                        perror("write stdout");
                    exit_status = err == EPIPE ? 0 : 1;
                    break;
                }
            }
        }

        // rendering body
        for (int j = 1; j < board.height; j++)        // scroll up
            for (int i = 0; i < board.width; i++)
                board.cells[i + (j-1)*board.width] = board.cells[i + j*board.width];

        for (int j = 0; j < board.height; j++)
            line_blur(board.cells, j * board.width, 1, board.width);

        for (int i = 0; i < board.width; i++)
            line_blur(board.cells, i, board.width, board.height);

        for (int i = 0; i < board.width; i++) {       // add heat to the bed
            int idx = i + (board.height-1) * board.width;
            if (!(rng_next(&rng) % 32))
                board.cells[idx] = (uint8_t)(128 + rng_next(&rng) % 128);   // sparks
            else
                board.cells[idx] = board.cells[idx] < 16 ? 16 : board.cells[idx];
        }

        for (int i = 0; i < board.width * board.height; i++) // cool
            if (rng_next(&rng) % 2 && board.cells[i] > 0)
                board.cells[i]--;

        char *out = board.frame;
        memcpy(out, HOME_SEQ, sizeof(HOME_SEQ) - 1);
        out += sizeof(HOME_SEQ) - 1;
        for (int j = 0; j < board.height; j++) {      // show the buffer
            for (int i = 0; i < board.width; i++) {
                uint8_t v = board.cells[i + j*board.width];
                memcpy(out, palette[v], cell_len[v]);
                out += cell_len[v];
            }
            memcpy(out, RESET_BG, sizeof(RESET_BG) - 1);
            out += sizeof(RESET_BG) - 1;
            if (j < board.height - 1) {
                *out++ = '\r';
                *out++ = '\n';
            }
        }
        if (write_all(board.frame, (size_t)(out - board.frame)) < 0) {
            int err = errno;
            if (err != EPIPE)
                perror("write stdout");
            exit_status = err == EPIPE ? 0 : 1;
            break;
        }
        if (stop_requested)
            break;

        struct timespec now;
        if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
            perror("clock_gettime");
            exit_status = 1;
            break;
        }
        next_frame = timespec_add(&next_frame, &frame_period);
        if (timespec_cmp(&next_frame, &now) < 0)
            next_frame = timespec_add(&now, &frame_period);
        int rc = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &next_frame, NULL);
        if (rc != 0 && rc != EINTR) {
            errno = rc;
            perror("clock_nanosleep");
            exit_status = 1;
            break;
        }
    }
    board_free(&board);
    return exit_status;
}