#ifndef FIRE_H
#define FIRE_H

#include <stdint.h>

#define FIRE_MIN_WIDTH 2
#define FIRE_MIN_HEIGHT 2

typedef struct {
    int width;
    int height;
    unsigned char *cells;
} Fire;

typedef struct {
    uint64_t state;
} Rng;

void rng_seed(Rng *rng, uint64_t seed);
uint64_t rng_next(Rng *rng);

int fire_init(Fire *fire, int width, int height);
int fire_resize(Fire *fire, int width, int height);
void fire_free(Fire *fire);
void fire_step(Fire *fire, Rng *rng);

#endif
