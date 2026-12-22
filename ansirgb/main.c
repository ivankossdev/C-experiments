#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25
#define FPS 30

#define CLEAR_SEQ "\033[2J"
#define HOME_SEQ  "\033[H"
#define RESET_BG  "\033[49m"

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

static unsigned char fire[WIDTH * HEIGHT];

void line_blur(int offset, int step, int nsteps) {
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

    size_t frame_cap = (sizeof(HOME_SEQ) - 1)
                     + (size_t)WIDTH * HEIGHT * max_cell_len
                     + (size_t)HEIGHT * (sizeof(RESET_BG) - 1)
                     + (size_t)(HEIGHT - 1) * 2;
    char *frame = malloc(frame_cap);
    if (!frame) {
        perror("malloc");
        return 1;
    }

    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        free(frame);
        return 1;
    }

    if (write_all(CLEAR_SEQ, sizeof(CLEAR_SEQ) - 1) < 0) {
        int err = errno;
        if (err != EPIPE)
            perror("write stdout");
        free(frame);
        return err == EPIPE ? 0 : 1;
    }

    for (;;) {
        // rendering body
        {
            for (int j = 1; j<HEIGHT; j++)        // scroll up
                for (int i = 0; i<WIDTH; i++)
                    fire[i+(j-1)*WIDTH] = fire[i+j*WIDTH] ;

            for (int j = 0; j<HEIGHT; j++)
                line_blur(j*WIDTH, 1, WIDTH);

            for (int i = 0; i<WIDTH; i++)
                line_blur(i, WIDTH, HEIGHT);
            // fire[rand()%(WIDTH*HEIGHT)] = 255;

            for (int i = 0; i<WIDTH; i++) {       // add heat to the bed
                int idx = i+(HEIGHT-1)*WIDTH;
                if (!(rng_next(&rng) % 32))
                    fire[idx] = (uint8_t)(128 + rng_next(&rng) % 128);   // sparks
                else
                    fire[idx] = fire[idx]<16 ? 16 : fire[idx];
            }
            
            for (int i = 0; i< WIDTH*HEIGHT; i++) // cool
                if (rng_next(&rng) % 2 && fire[i]>0)
                    fire[i]--;
        }

        char *out = frame;
        memcpy(out, HOME_SEQ, sizeof(HOME_SEQ) - 1);
        out += sizeof(HOME_SEQ) - 1;
        for (int j = 0; j<HEIGHT; j++) {      // show the buffer
            for (int i = 0; i<WIDTH; i++) {
                uint8_t v = fire[i+j*WIDTH];
                memcpy(out, palette[v], cell_len[v]);
                out += cell_len[v];
            }
            memcpy(out, RESET_BG, sizeof(RESET_BG) - 1);
            out += sizeof(RESET_BG) - 1;
            if (j < HEIGHT-1) {
                *out++ = '\r';
                *out++ = '\n';
            }
        }
        if (write_all(frame, (size_t)(out - frame)) < 0) {
            int err = errno;
            if (err != EPIPE)
                perror("write stdout");
            free(frame);
            return err == EPIPE ? 0 : 1;
        }
        usleep(1000000/FPS);
    }
    free(frame);
    return 0;
}