#ifndef AUDIO_H
#define AUDIO_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#define AUDIO_RATE_MIN 8000u
#define AUDIO_RATE_MAX 192000u

typedef enum {
    AUDIO_SOURCE_CAPTURE,
    AUDIO_SOURCE_FILE
} AudioSource;

typedef struct {
    AudioSource source;
    int fd;               /* поток PCM: pipe от arecord или raw-файл */
    int err_fd;           /* stderr процесса arecord, иначе -1 */
    pid_t pid;            /* pid arecord, иначе -1 */
    unsigned int rate;
    int eof;
    int read_errno;
    int exit_code;        /* код arecord после AudioClose, иначе -1 */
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

/* Забирает накопленный stderr дочернего arecord (без блокировки). */
void AudioDrainErrors(Audio *audio);

/* Останавливает arecord, дожидается процесса и закрывает дескрипторы. */
void AudioClose(Audio *audio);

#endif /* AUDIO_H */
