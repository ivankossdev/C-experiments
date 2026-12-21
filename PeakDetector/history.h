#ifndef HISTORY_H
#define HISTORY_H

#include <stddef.h>

/* История пиков: раз в interval секунд сохраняется максимум за интервал. */
#define HISTORY_MAX 512

typedef struct {
    double data[HISTORY_MAX];
    size_t capacity;
    size_t count;
    size_t next;
    double interval;
    double next_time;
    double interval_max;
    int started;
} History;

void HistoryInit(History *history, double interval);
void HistoryAdd(History *history, double value, double now_seconds);

size_t HistoryCount(const History *history);
/* Индекс 0 — самый старый из сохранённых, count - 1 — самый новый. */
double HistoryGet(const History *history, size_t index);

#endif /* HISTORY_H */
