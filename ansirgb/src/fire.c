#include "fire.h"

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static void line_blur(unsigned char *cells, int offset, int step, int nsteps) {
    uint8_t circ[3] = {0, cells[offset], cells[offset+step]};
    int beg = 1;
    for (int i = 0; i < nsteps; i++) {
        cells[offset] = (uint8_t)((circ[0] + circ[1] + circ[2]) / 3);
        circ[(beg++ + 2) % 3] = i + 2 < nsteps ? cells[offset + 2*step] : 0;
        offset += step;
    }
}

void rng_seed(Rng *rng, uint64_t seed) {
    rng->state = seed;
}

uint64_t rng_next(Rng *rng) {
    uint64_t z = (rng->state += UINT64_C(0x9E3779B97F4A7C15));
    z = (z ^ (z >> 30)) * UINT64_C(0xBF58476D1CE4E5B9);
    z = (z ^ (z >> 27)) * UINT64_C(0x94D049BB133111EB);
    return z ^ (z >> 31);
}

static int fire_alloc(Fire *fire, int width, int height) {
    if ((size_t)width > SIZE_MAX / (size_t)height) {
        errno = ENOMEM;
        return -1;
    }
    unsigned char *cells = calloc((size_t)width * (size_t)height, sizeof *cells);
    if (cells == NULL)
        return -1;
    fire->width = width;
    fire->height = height;
    fire->cells = cells;
    return 0;
}

int fire_init(Fire *fire, int width, int height) {
    if (width < FIRE_MIN_WIDTH || height < FIRE_MIN_HEIGHT) {
        errno = EINVAL;
        return -1;
    }
    return fire_alloc(fire, width, height);
}

int fire_resize(Fire *fire, int width, int height) {
    if (width < FIRE_MIN_WIDTH || height < FIRE_MIN_HEIGHT) {
        errno = EINVAL;
        return -1;
    }
    if (width == fire->width && height == fire->height)
        return 0;
    if ((size_t)width > SIZE_MAX / (size_t)height) {
        errno = ENOMEM;
        return -1;
    }
    unsigned char *cells = calloc((size_t)width * (size_t)height, sizeof *cells);
    if (cells == NULL)
        return -1;
    int copy_width = fire->width < width ? fire->width : width;
    int copy_height = fire->height < height ? fire->height : height;
    for (int j = 0; j < copy_height; j++) {
        memcpy(cells + (size_t)j * (size_t)width,
               fire->cells + (size_t)j * (size_t)fire->width,
               (size_t)copy_width);
    }
    free(fire->cells);
    fire->width = width;
    fire->height = height;
    fire->cells = cells;
    return 0;
}

void fire_free(Fire *fire) {
    free(fire->cells);
    fire->cells = NULL;
    fire->width = 0;
    fire->height = 0;
}

void fire_step(Fire *fire, Rng *rng) {
    for (int j = 1; j < fire->height; j++) {
        for (int i = 0; i < fire->width; i++) {
            fire->cells[i + (j - 1) * fire->width] = fire->cells[i + j * fire->width];
        }
    }

    for (int j = 0; j < fire->height; j++)
        line_blur(fire->cells, j * fire->width, 1, fire->width);

    for (int i = 0; i < fire->width; i++)
        line_blur(fire->cells, i, fire->width, fire->height);

    for (int i = 0; i < fire->width; i++) {
        int idx = i + (fire->height - 1) * fire->width;
        if (!(rng_next(rng) % 32))
            fire->cells[idx] = (uint8_t)(128 + rng_next(rng) % 128);
        else
            fire->cells[idx] = fire->cells[idx] < 16 ? 16 : fire->cells[idx];
    }

    size_t total = (size_t)fire->width * (size_t)fire->height;
    for (size_t i = 0; i < total; i++) {
        if (rng_next(rng) % 2 && fire->cells[i] > 0)
            fire->cells[i]--;
    }
}
