#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "audio.h"

static int failures;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__,          \
                    #condition);                                             \
            failures++;                                                      \
        }                                                                    \
    } while (0)

static int WriteAll(int fd, const unsigned char *data, size_t length) {
    while (length > 0) {
        ssize_t written = write(fd, data, length);

        if (written < 0) {
            return -1;
        }
        data += written;
        length -= (size_t) written;
    }
    return 0;
}

static void TestAudioFile(void) {
    static const unsigned char bytes[] = {
        0x01, 0x00,             /* 1 */
        0xff, 0x7f,             /* 32767 */
        0x00, 0x80,             /* -32768 */
        0xff, 0xff,             /* -1 */
        0x42                    /* неполный отсчёт в конце */
    };
    char path[] = "/tmp/peakdetector_audio_XXXXXX";
    char empty_path[] = "/tmp/peakdetector_empty_XXXXXX";
    char error[128];
    int fd = mkstemp(path);
    int empty_fd = mkstemp(empty_path);
    Audio audio;
    int16_t samples[8];
    long got;

    CHECK(fd >= 0);
    CHECK(empty_fd >= 0);
    if (fd < 0 || empty_fd < 0) {
        if (fd >= 0) {
            close(fd);
        }
        if (empty_fd >= 0) {
            close(empty_fd);
        }
        if (path[0] != '\0') {
            unlink(path);
        }
        if (empty_path[0] != '\0') {
            unlink(empty_path);
        }
        return;
    }

    CHECK(WriteAll(fd, bytes, sizeof bytes) == 0);
    close(fd);
    close(empty_fd);

    CHECK(AudioFileOpen(&audio, path, 48000, error, sizeof error) == 0);
    if (audio.fd >= 0) {
        CHECK(audio.source == AUDIO_SOURCE_FILE);
        CHECK(audio.rate == 48000u);

        got = AudioRead(&audio, samples, 2);
        CHECK(got == 2);
        CHECK(samples[0] == 1);
        CHECK(samples[1] == 32767);

        got = AudioRead(&audio, samples, 8);
        CHECK(got == 2);
        CHECK(samples[0] == -32768);
        CHECK(samples[1] == -1);

        got = AudioRead(&audio, samples, 8);
        CHECK(got == -1);
        CHECK(audio.eof);

        got = AudioRead(&audio, samples, 8);
        CHECK(got == -1);
    }
    AudioClose(&audio);

    CHECK(AudioFileOpen(&audio, empty_path, 48000, error, sizeof error) != 0);
    CHECK(AudioFileOpen(&audio, "/dev/null", 48000, error, sizeof error) != 0);
    CHECK(AudioFileOpen(&audio, "/tmp/нет_такого_файла_peakdetector", 48000,
                        error, sizeof error) != 0);
    CHECK(AudioCaptureOpen(&audio, "default", 0, error, sizeof error) != 0);
    CHECK(AudioCaptureOpen(&audio, "", 48000, error, sizeof error) != 0);

    unlink(path);
    unlink(empty_path);
}

int main(void) {
    TestAudioFile();

    if (failures == 0) {
        printf("OK: все тесты пройдены\n");
        return EXIT_SUCCESS;
    }
    fprintf(stderr, "FAILED: %d проверок\n", failures);
    return EXIT_FAILURE;
}
