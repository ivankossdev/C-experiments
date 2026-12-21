#ifndef RENDER_H
#define RENDER_H

#include "history.h"
#include "meter.h"

typedef struct {
    const Meter *meter;
    const History *history;
    const char *source_label;
    unsigned int sample_rate;
    unsigned int fps;
} RenderView;

/* Заполняет pic текущим кадром (рамка + показания). Вывод — через DrawObj. */
void RenderScreen(const RenderView *view);

#endif /* RENDER_H */
