#ifndef METER_H
#define METER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Порог индикатора CLIP — отсчёт полной шкалы. */
#define METER_CLIP_MAGNITUDE 32767u

#define METER_DEFAULT_FLOOR_DB (-60.0)
#define METER_DEFAULT_HOLD_SECONDS 1.5
#define METER_DEFAULT_RELEASE_DB_PER_S 24.0
#define METER_DEFAULT_BAR_ATTACK_DB_PER_S 80.0
#define METER_DEFAULT_BAR_RELEASE_DB_PER_S 24.0
#define METER_DEFAULT_CLIP_SECONDS 1.0

typedef struct {
    double floor_db;
    double hold_seconds;
    double release_db_per_s;
    double bar_attack_db_per_s;  /* скорость подъёма сглаженного столбика */
    double bar_release_db_per_s; /* скорость спада сглаженного столбика */
    double clip_seconds;
} MeterConfig;

typedef struct {
    MeterConfig config;
    double peak_db;      /* пик последнего окна, -inf для тишины */
    double hold_db;      /* удерживаемый пик, не ниже floor_db */
    double max_db;       /* максимум с начала измерения */
    double bar_db;       /* сглаженный уровень столбика, не ниже floor_db */
    double hold_until;   /* до какого времени удерживается hold_db */
    double clip_until;   /* до какого времени горит CLIP */
    double last_time;    /* время предыдущего обновления */
    bool has_time;
    bool clipping;
    bool clip_seen;
} Meter;

void MeterDefaultConfig(MeterConfig *config);
void MeterInit(Meter *meter, const MeterConfig *config);
void MeterReset(Meter *meter);

unsigned int MeterPeakMagnitude(const int16_t *samples, size_t count);
double MeterDbfsFromMagnitude(unsigned int magnitude);

/* Обрабатывает накопленный пик окна. samples - число отсчётов в окне. */
void MeterUpdatePeak(Meter *meter, unsigned int peak_magnitude,
                     size_t sample_count, double now_seconds);
void MeterUpdate(Meter *meter, const int16_t *samples, size_t count,
                 double now_seconds);

/* Формат значения для поля вывода: ровно 10 символов либо усечение. */
void MeterFormatDbfs(char *buffer, size_t size, double db);

#endif /* METER_H */
