#include <errno.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "fire.h"
#include "render.h"
#include "term.h"

#define FPS 30

static volatile sig_atomic_t stop_requested;
static volatile sig_atomic_t resize_requested;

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

    Renderer renderer;
    renderer_init(&renderer);

    if (install_signal_handlers() != 0) {
        perror("sigaction");
        return 1;
    }

    int width, height;
    term_size(&width, &height);
    if (width < FIRE_MIN_WIDTH || height < FIRE_MIN_HEIGHT) {
        fprintf(stderr, "ansirgb: terminal too small (%dx%d), need at least %dx%d\n",
                width, height, FIRE_MIN_WIDTH, FIRE_MIN_HEIGHT);
        return 1;
    }

    Fire fire;
    if (fire_init(&fire, width, height) != 0) {
        perror("fire_init");
        return 1;
    }

    FrameBuffer frame_buffer = {0};

    TermResult term_status = term_init();
    if (term_status != TERM_OK) {
        fire_free(&fire);
        return term_status == TERM_CLOSED ? 0 : 1;
    }

    term_status = term_clear();
    if (term_status != TERM_OK) {
        fire_free(&fire);
        return term_status == TERM_CLOSED ? 0 : 1;
    }

    struct timespec next_frame;
    if (clock_gettime(CLOCK_MONOTONIC, &next_frame) != 0) {
        perror("clock_gettime");
        fire_free(&fire);
        return 1;
    }
    const struct timespec frame_period = {0, 1000000000L / FPS};

    int exit_status = 0;
    while (!stop_requested) {
        if (resize_requested) {
            resize_requested = 0;
            int new_width, new_height;
            term_size(&new_width, &new_height);
            if (new_width < FIRE_MIN_WIDTH || new_height < FIRE_MIN_HEIGHT) {
                fprintf(stderr,
                        "ansirgb: terminal too small (%dx%d), need at least %dx%d\n",
                        new_width, new_height, FIRE_MIN_WIDTH, FIRE_MIN_HEIGHT);
                exit_status = 1;
                break;
            }
            if (new_width != fire.width || new_height != fire.height) {
                if (fire_resize(&fire, new_width, new_height) != 0) {
                    perror("fire_resize");
                    exit_status = 1;
                    break;
                }
                term_status = term_clear();
                if (term_status != TERM_OK) {
                    exit_status = term_status == TERM_CLOSED ? 0 : 1;
                    break;
                }
            }
        }

        fire_step(&fire, &rng);

        size_t frame_len = 0;
        if (render_frame(&renderer, &fire, &frame_buffer, &frame_len) != 0) {
            perror("render_frame");
            exit_status = 1;
            break;
        }
        term_status = term_write(frame_buffer.data, frame_len);
        if (term_status != TERM_OK) {
            exit_status = term_status == TERM_CLOSED ? 0 : 1;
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

    render_buffer_free(&frame_buffer);
    fire_free(&fire);
    return exit_status;
}
