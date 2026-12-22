#ifndef RENDER_H
#define RENDER_H

#include <stddef.h>

#include "fire.h"

typedef struct {
    size_t cell_len[256];
    size_t max_cell_len;
} Renderer;

typedef struct {
    char *data;
    size_t capacity;
} FrameBuffer;

void renderer_init(Renderer *renderer);
int render_frame(const Renderer *renderer, const Fire *fire,
                 FrameBuffer *buffer, size_t *frame_len);
void render_buffer_free(FrameBuffer *buffer);

#endif
