#ifndef AUDIO_H
#define AUDIO_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#define AUDIO_RATE_MIN 8000u
#define AUDIO_RATE_MAX 192000u
#define AUDIO_PIPEWIRE_DEFAULT_SINK "@DEFAULT_SINK@"
/* Без этого свойства WirePlumber подключает захват к источнику по умолчанию. */
#define AUDIO_PIPEWIRE_MONITOR_PROPERTY "{\"stream.capture.sink\":true}"

typedef enum {
    AUDIO_SOURCE_CAPTURE,
    AUDIO_SOURCE_FILE
} AudioSource;

typedef struct {
    AudioSource source;
    int fd;               /* поток PCM: pipe процесса захвата или raw-файл */
    int err_fd;           /* stderr процесса захвата, иначе -1 */
    pid_t pid;            /* pid процесса захвата, иначе -1 */
    unsigned int rate;
    int eof;
    int read_errno;
    int exit_code;        /* код процесса после AudioClose, иначе -1 */
    unsigned char tail[2];
    size_t tail_len;
    char child_error[512];
    size_t child_error_len;
} Audio;

/*
 * Запускает arecord и читает S16_LE mono с его stdout.
 * Возвращает 0 при успехе, -1 при ошибке (текст в err).
 */
int AudioCaptureOpen(Audio *audio, const char *device, unsigned int rate,
                     char *err, size_t err_size);

/*
 * Запускает pw-record и читает S16LE mono с монитора target
 * (например, AUDIO_PIPEWIRE_DEFAULT_SINK). Захват подключается к
 * monitor-портам sink-а, а не к источнику по умолчанию.
 * Возвращает 0 при успехе, -1 при ошибке (текст в err).
 */
int AudioMonitorOpen(Audio *audio, const char *target, unsigned int rate,
                     char *err, size_t err_size);

/*
 * Открывает готовый raw-файл S16_LE mono (без заголовка).
 * Возвращает 0 при успехе, -1 при ошибке (текст в err).
 */
int AudioFileOpen(Audio *audio, const char *path, unsigned int rate,
                  char *err, size_t err_size);

/*
 * Читает до max_samples отсчётов. Возвращает число отсчётов, 0 если
 * данных пока нет (неблокирующий источник), -1 при EOF, -2 при ошибке.
 */
long AudioRead(Audio *audio, int16_t *samples, size_t max_samples);

/* Забирает накопленный stderr дочернего процесса (без блокировки). */
void AudioDrainErrors(Audio *audio);

/* Останавливает дочерний процесс, дожидается его и закрывает дескрипторы. */
void AudioClose(Audio *audio);

#endif /* AUDIO_H */
