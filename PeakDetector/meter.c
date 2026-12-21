#include "meter.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

void MeterDefaultConfig(MeterConfig *config) {
    if (config == NULL) {
        return;
    }
    config->floor_db = METER_DEFAULT_FLOOR_DB;
    config->hold_seconds = METER_DEFAULT_HOLD_SECONDS;
    config->release_db_per_s = METER_DEFAULT_RELEASE_DB_PER_S;
    config->clip_seconds = METER_DEFAULT_CLIP_SECONDS;
}

void MeterInit(Meter *meter, const MeterConfig *config) {
    if (meter == NULL) {
        return;
    }
    if (config != NULL) {
        meter->config = *config;
    } else {
        MeterDefaultConfig(&meter->config);
    }
    MeterReset(meter);
}

void MeterReset(Meter *meter) {
    if (meter == NULL) {
        return;
    }
    meter->peak_db = -INFINITY;
    meter->hold_db = meter->config.floor_db;
    meter->max_db = -INFINITY;
    meter->hold_until = 0.0;
    meter->clip_until = 0.0;
    meter->last_time = 0.0;
    meter->has_time = false;
    meter->clipping = false;
    meter->clip_seen = false;
}

unsigned int MeterPeakMagnitude(const int16_t *samples, size_t count) {
    unsigned int maximum = 0;
    size_t i;

    if (samples == NULL) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        int value = (int) samples[i];
        unsigned int magnitude = value < 0 ? (unsigned int) (-value)
                                          : (unsigned int) value;

        if (magnitude > maximum) {
            maximum = magnitude;
        }
    }
    return maximum;
}

double MeterDbfsFromMagnitude(unsigned int magnitude) {
    if (magnitude == 0u) {
        return -INFINITY;
    }
    if (magnitude > 32768u) {
        magnitude = 32768u;
    }
    return 20.0 * log10((double) magnitude / 32768.0);
}

void MeterUpdatePeak(Meter *meter, unsigned int peak_magnitude,
                     size_t sample_count, double now_seconds) {
    double peak_db;
    double held_candidate;

    if (meter == NULL) {
        return;
    }

    peak_db = sample_count == 0 ? -INFINITY
                                : MeterDbfsFromMagnitude(peak_magnitude);
    meter->peak_db = peak_db;
    if (peak_db > meter->max_db) {
        meter->max_db = peak_db;
    }

    if (peak_magnitude >= METER_CLIP_MAGNITUDE) {
        meter->clipping = true;
        meter->clip_seen = true;
        meter->clip_until = now_seconds + meter->config.clip_seconds;
    } else if (now_seconds >= meter->clip_until) {
        meter->clipping = false;
    }

    if (!meter->has_time) {
        meter->has_time = true;
        meter->last_time = now_seconds;
        meter->hold_until = now_seconds;
    }

    /* Тишина не должна «поднимать» полку удержания выше floor_db. */
    held_candidate = isfinite(peak_db) ? peak_db : meter->config.floor_db;
    if (held_candidate < meter->config.floor_db) {
        held_candidate = meter->config.floor_db;
    }

    if (held_candidate > meter->hold_db) {
        meter->hold_db = held_candidate;
        meter->hold_until = now_seconds + meter->config.hold_seconds;
    } else if (now_seconds > meter->hold_until) {
        double from = meter->last_time > meter->hold_until
                          ? meter->last_time
                          : meter->hold_until;
        double elapsed = now_seconds > from ? now_seconds - from : 0.0;

        meter->hold_db -= meter->config.release_db_per_s * elapsed;
        if (meter->hold_db < held_candidate) {
            meter->hold_db = held_candidate;
        }
        if (meter->hold_db < meter->config.floor_db) {
            meter->hold_db = meter->config.floor_db;
        }
    }

    meter->last_time = now_seconds;
}

void MeterUpdate(Meter *meter, const int16_t *samples, size_t count,
                 double now_seconds) {
    unsigned int magnitude;

    if (meter == NULL) {
        return;
    }
    magnitude = MeterPeakMagnitude(samples, count);
    MeterUpdatePeak(meter, magnitude, samples == NULL ? 0 : count,
                    now_seconds);
}

void MeterFormatDbfs(char *buffer, size_t size, double db) {
    if (buffer == NULL || size == 0) {
        return;
    }
    if (!isfinite(db)) {
        (void) snprintf(buffer, size, "%10s", "-inf dBFS");
        return;
    }
    if (db > -0.05) {
        db = 0.0;
    }
    (void) snprintf(buffer, size, "%5.1f dBFS", db);
}
