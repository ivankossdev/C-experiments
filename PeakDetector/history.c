#include "history.h"

#include <math.h>

void HistoryInit(History *history, double interval) {
    size_t i;

    if (history == NULL) {
        return;
    }
    for (i = 0; i < HISTORY_MAX; i++) {
        history->data[i] = -INFINITY;
    }
    history->capacity = HISTORY_MAX;
    history->count = 0;
    history->next = 0;
    history->interval = interval > 0.0 ? interval : 0.1;
    history->next_time = 0.0;
    history->interval_max = -INFINITY;
    history->started = 0;
}

static void HistoryPush(History *history, double value) {
    history->data[history->next] = value;
    history->next = (history->next + 1) % history->capacity;
    if (history->count < history->capacity) {
        history->count++;
    }
}

void HistoryAdd(History *history, double value, double now_seconds) {
    if (history == NULL) {
        return;
    }
    if (!history->started) {
        history->started = 1;
        history->next_time = now_seconds + history->interval;
        history->interval_max = value;
        return;
    }

    /*
     * Текущее значение на границе интервала относится уже к следующему:
     * так один и тот же отсчёт не попадает в оба интервала.
     * Допуск в 1 нс убирает промахи из-за двоичного представления времени.
     */
    if (now_seconds + 1e-9 >= history->next_time) {
        HistoryPush(history, history->interval_max);
        history->interval_max = value;
        history->next_time += history->interval;
        if (history->next_time <= now_seconds + 1e-9) {
            history->next_time = now_seconds + history->interval;
        }
    } else if (value > history->interval_max) {
        history->interval_max = value;
    }
}

size_t HistoryCount(const History *history) {
    if (history == NULL) {
        return 0;
    }
    return history->count;
}

double HistoryGet(const History *history, size_t index) {
    size_t oldest;

    if (history == NULL || index >= history->count) {
        return -INFINITY;
    }
    oldest = (history->next + history->capacity - history->count) %
             history->capacity;
    return history->data[(oldest + index) % history->capacity];
}
