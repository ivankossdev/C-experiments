#include "render.h"

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define HOME_SEQ "\033[H"
#define RESET_BG "\033[49m"

static const char *const palette[256] = {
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

void renderer_init(Renderer *renderer) {
    renderer->max_cell_len = 0;
    for (int k = 0; k < 256; k++) {
        renderer->cell_len[k] = strlen(palette[k]);
        if (renderer->cell_len[k] > renderer->max_cell_len)
            renderer->max_cell_len = renderer->cell_len[k];
    }
}

static size_t frame_capacity(const Renderer *renderer, int width, int height) {
    if (width <= 0 || height <= 0 || renderer->max_cell_len == 0)
        return 0;
    const size_t overhead = (sizeof(HOME_SEQ) - 1)
                          + (size_t)height * (sizeof(RESET_BG) - 1)
                          + (size_t)(height - 1) * 2;
    if ((size_t)width > SIZE_MAX / (size_t)height)
        return 0;
    size_t cells = (size_t)width * (size_t)height;
    if (cells > (SIZE_MAX - overhead) / renderer->max_cell_len)
        return 0;
    return overhead + cells * renderer->max_cell_len;
}

static int reserve_frame(FrameBuffer *buffer, size_t need) {
    if (buffer->capacity >= need)
        return 0;
    char *data = realloc(buffer->data, need);
    if (data == NULL)
        return -1;
    buffer->data = data;
    buffer->capacity = need;
    return 0;
}

int render_frame(const Renderer *renderer, const Fire *fire,
                 FrameBuffer *buffer, size_t *frame_len) {
    if (renderer == NULL || fire == NULL || buffer == NULL || frame_len == NULL) {
        errno = EINVAL;
        return -1;
    }
    if (fire->width <= 0 || fire->height <= 0 || fire->cells == NULL) {
        errno = EINVAL;
        return -1;
    }
    size_t need = frame_capacity(renderer, fire->width, fire->height);
    if (need == 0) {
        errno = ENOMEM;
        return -1;
    }
    if (reserve_frame(buffer, need) != 0)
        return -1;

    char *out = buffer->data;
    memcpy(out, HOME_SEQ, sizeof(HOME_SEQ) - 1);
    out += sizeof(HOME_SEQ) - 1;
    for (int j = 0; j < fire->height; j++) {
        for (int i = 0; i < fire->width; i++) {
            uint8_t v = fire->cells[i + j * fire->width];
            memcpy(out, palette[v], renderer->cell_len[v]);
            out += renderer->cell_len[v];
        }
        memcpy(out, RESET_BG, sizeof(RESET_BG) - 1);
        out += sizeof(RESET_BG) - 1;
        if (j < fire->height - 1) {
            *out++ = '\r';
            *out++ = '\n';
        }
    }
    *frame_len = (size_t)(out - buffer->data);
    return 0;
}

void render_buffer_free(FrameBuffer *buffer) {
    free(buffer->data);
    buffer->data = NULL;
    buffer->capacity = 0;
}
