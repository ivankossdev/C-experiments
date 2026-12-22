#include <math.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "audio.h"
#include "frame.h"
#include "history.h"
#include "meter.h"
#include "render.h"
#include "sources.h"

static int failures;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__,          \
                    #condition);                                             \
            failures++;                                                      \
        }                                                                    \
    } while (0)

#define CHECK_NEAR(actual, expected, epsilon)                                \
    do {                                                                     \
        double actual_value_ = (actual);                                     \
        double expected_value_ = (expected);                                 \
        if (!(fabs(actual_value_ - expected_value_) <= (epsilon))) {         \
            fprintf(stderr, "FAIL %s:%d: %s = %.9f, ожидалось %.9f\n",        \
                    __FILE__, __LINE__, #actual, actual_value_,              \
                    expected_value_);                                        \
            failures++;                                                      \
        }                                                                    \
    } while (0)

static int RowContains(int y, const char *text) {
    return strstr(pic[y], text) != NULL;
}

static int CountCharInRow(int y, int from_x, int to_x, char ch) {
    int x;
    int count = 0;

    for (x = from_x; x <= to_x; x++) {
        if (pic[y][x] == ch) {
            count++;
        }
    }
    return count;
}

static int CountCharInRect(int from_x, int to_x, int from_y, int to_y,
                           char ch) {
    int x;
    int y;
    int count = 0;

    for (y = from_y; y <= to_y; y++) {
        for (x = from_x; x <= to_x; x++) {
            if (pic[y][x] == ch) {
                count++;
            }
        }
    }
    return count;
}

static int CountSubstring(const char *text, const char *needle) {
    int count = 0;
    size_t length;

    if (text == NULL || needle == NULL || needle[0] == '\0') {
        return 0;
    }
    length = strlen(needle);
    while ((text = strstr(text, needle)) != NULL) {
        count++;
        text += length;
    }
    return count;
}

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

static void TestAudioMonitor(void) {
    char dir_template[] = "/tmp/peakdetector_monitor_XXXXXX";
    char script_path[256];
    char args_path[256];
    const char *old_path;
    char *saved_path = NULL;
    char error[128];
    char args[512];
    Audio audio;
    int16_t samples[8];
    struct pollfd pfd;
    FILE *file;
    long got;
    size_t length;
    int path_changed = 0;
    int result;
    char *dir;

    CHECK(AudioMonitorOpen(&audio, NULL, 48000, error, sizeof error) != 0);
    CHECK(AudioMonitorOpen(&audio, AUDIO_PIPEWIRE_DEFAULT_SINK, 0, error,
                           sizeof error) != 0);

    dir = mkdtemp(dir_template);
    CHECK(dir != NULL);
    if (dir == NULL) {
        return;
    }

    (void) snprintf(script_path, sizeof script_path, "%s/pw-record", dir);
    (void) snprintf(args_path, sizeof args_path, "%s/args", dir);

    file = fopen(script_path, "w");
    CHECK(file != NULL);
    if (file != NULL) {
        fprintf(file,
                "#!/bin/sh\n"
                "if [ \"$1\" = \"-a\" ] && [ \"$2\" = \"-h\" ]; then\n"
                "    exit 0\n"
                "fi\n"
                "printf '%%s\\n' \"$@\" > '%s'\n"
                "printf '\\001\\000\\002\\000\\003\\000'\n",
                args_path);
        fclose(file);
    }
    CHECK(chmod(script_path, 0755) == 0);

    old_path = getenv("PATH");
    if (old_path != NULL) {
        saved_path = strdup(old_path);
        CHECK(saved_path != NULL);
    }
    if (old_path == NULL || saved_path != NULL) {
        CHECK(setenv("PATH", dir, 1) == 0);
        path_changed = 1;

        result = AudioMonitorOpen(&audio, AUDIO_PIPEWIRE_DEFAULT_SINK, 48000,
                                  error, sizeof error);
        CHECK(result == 0);
        if (result == 0) {
            pfd.fd = audio.fd;
            pfd.events = POLLIN;
            pfd.revents = 0;
            CHECK(poll(&pfd, 1, 1000) > 0);

            got = AudioRead(&audio, samples, 8);
            CHECK(got == 3);
            CHECK(samples[0] == 1 && samples[1] == 2 && samples[2] == 3);
            AudioClose(&audio);
        }
    }

    if (path_changed) {
        if (saved_path != NULL) {
            CHECK(setenv("PATH", saved_path, 1) == 0);
        } else {
            CHECK(unsetenv("PATH") == 0);
        }
    }
    free(saved_path);

    file = fopen(args_path, "r");
    CHECK(file != NULL);
    if (file != NULL) {
        length = fread(args, 1, sizeof args - 1, file);
        args[length] = '\0';
        fclose(file);
        CHECK(strstr(args,
                     "-a\n-P\n{\"stream.capture.sink\":true}\n") != NULL);
        CHECK(strstr(args, "--target\n@DEFAULT_SINK@\n") != NULL);
        CHECK(strstr(args, "--rate\n48000\n") != NULL);
        CHECK(strstr(args, "--channels\n1\n") != NULL);
        CHECK(strstr(args, "--format\ns16\n") != NULL);
    }

    unlink(script_path);
    unlink(args_path);
    rmdir(dir);
}

static void TestFrame(void) {
    int x;
    int y;

    SetFrame(1000, 1000, -5, -7);
    CHECK(FrameW() == FRAME_MAX_W);
    CHECK(FrameH() == FRAME_MAX_H);
    CHECK(FrameLeft() == 0);
    CHECK(FrameTop() == 0);

    SetFrame(1, 1, 0, 0);
    CHECK(FrameW() == 3);
    CHECK(FrameH() == 3);

    SetFrame(60, 18, 0, 0);
    InitFrame();
    CHECK(FrameW() == 60 && FrameH() == 18);
    for (y = 0; y < FRAME_MAX_H; y++) {
        CHECK(pic[y][FRAME_MAX_W] == '\0');
    }
    for (x = 0; x < 60; x++) {
        CHECK(pic[0][x] == '#');
        CHECK(pic[17][x] == '#');
    }
    for (y = 0; y < 18; y++) {
        CHECK(pic[y][0] == '#');
        CHECK(pic[y][59] == '#');
    }
    CHECK(pic[1][1] == ' ');
    CHECK(pic[16][17] == ' ');

    /* Запись не должна рвать рамку. */
    FramePrint(-2, 5, "abcd");
    CHECK(pic[5][0] == '#');
    CHECK(pic[5][1] == 'd');
    FramePrint(0, 1, "border");
    CHECK(pic[1][0] == '#');

    FramePrint(57, 6, "XYZ");
    CHECK(pic[6][57] == 'X');
    CHECK(pic[6][58] == 'Y');
    CHECK(pic[6][59] == '#');
    FramePrint(58, 7, "Q");
    CHECK(pic[7][58] == 'Q');
    FramePrint(60, 7, "Q");
    CHECK(pic[7][59] == '#');
    FramePrint(1, 0, "Q");
    CHECK(pic[0][1] == '#');
    FramePrint(1, 17, "Q");
    CHECK(pic[17][1] == '#');

    FramePut(0, 2, 'X');
    FramePut(59, 2, 'X');
    FramePut(2, 0, 'X');
    FramePut(2, 17, 'X');
    CHECK(pic[2][0] == '#' && pic[2][59] == '#');
    CHECK(pic[0][2] == '#' && pic[17][2] == '#');
}

static void TestDrawObj(void) {
    FILE *capture;
    int saved_stdout;
    char buffer[256];
    size_t length;
    static const char expected[] =
        "\033[5;3H##########"
        "\033[6;3H#AB      #"
        "\033[7;3H##########";

    capture = tmpfile();
    CHECK(capture != NULL);
    if (capture == NULL) {
        return;
    }

    (void) fflush(stdout);
    saved_stdout = dup(STDOUT_FILENO);
    CHECK(saved_stdout >= 0);
    if (saved_stdout >= 0) {
        if (dup2(fileno(capture), STDOUT_FILENO) >= 0) {
            SetFrame(10, 3, 2, 4);
            InitFrame();
            FramePrint(1, 1, "AB");
            DrawObj();
            (void) fflush(stdout);
            CHECK(dup2(saved_stdout, STDOUT_FILENO) >= 0);
        }
        close(saved_stdout);
    }

    rewind(capture);
    length = fread(buffer, 1, sizeof buffer - 1, capture);
    buffer[length] = '\0';
    fclose(capture);
    CHECK(strcmp(buffer, expected) == 0);
}

static void TestMeter(void) {
    MeterConfig config;
    Meter meter;
    int16_t silence[] = {0, 0};
    int16_t half[] = {16384, -16384};
    int16_t full[] = {32767};
    double expected_half = 20.0 * log10(16384.0 / 32768.0);
    double expected_full = 20.0 * log10(32767.0 / 32768.0);
    int16_t minimum[] = {-32768};
    char text[32];

    MeterDefaultConfig(&config);
    CHECK(config.floor_db == METER_DEFAULT_FLOOR_DB);
    CHECK(config.hold_seconds == METER_DEFAULT_HOLD_SECONDS);
    CHECK(config.release_db_per_s == METER_DEFAULT_RELEASE_DB_PER_S);
    CHECK(config.bar_attack_db_per_s == METER_DEFAULT_BAR_ATTACK_DB_PER_S);
    CHECK(config.bar_release_db_per_s == METER_DEFAULT_BAR_RELEASE_DB_PER_S);

    MeterInit(&meter, &config);
    CHECK(isinf(meter.peak_db) && meter.peak_db < 0.0);
    CHECK(meter.hold_db == config.floor_db);
    CHECK(meter.bar_db == config.floor_db);
    CHECK(isinf(meter.max_db) && meter.max_db < 0.0);
    CHECK(!meter.clipping && !meter.clip_seen);

    MeterUpdate(&meter, silence, 2, 0.0);
    CHECK(isinf(meter.peak_db) && meter.peak_db < 0.0);
    CHECK(meter.hold_db == config.floor_db);
    CHECK(!meter.clipping);

    MeterInit(&meter, &config);
    MeterUpdate(&meter, half, 2, 0.0);
    CHECK_NEAR(meter.peak_db, expected_half, 1e-9);
    CHECK_NEAR(meter.hold_db, expected_half, 1e-9);
    CHECK_NEAR(meter.max_db, expected_half, 1e-9);
    CHECK(!meter.clipping && !meter.clip_seen);

    MeterUpdate(&meter, full, 1, 0.5);
    CHECK_NEAR(meter.peak_db, expected_full, 1e-9);
    CHECK_NEAR(meter.hold_db, expected_full, 1e-9);
    CHECK_NEAR(meter.max_db, expected_full, 1e-9);
    CHECK(meter.clipping && meter.clip_seen);

    /* CLIP гаснет только после clip_seconds. */
    MeterUpdate(&meter, silence, 2, 0.9);
    CHECK(meter.clipping);
    MeterUpdate(&meter, silence, 2, 1.5);
    CHECK(!meter.clipping);

    /* HOLD держится hold_seconds, затем падает с release_db_per_s. */
    MeterUpdate(&meter, silence, 2, 2.0);
    CHECK_NEAR(meter.hold_db, expected_full, 1e-9);
    MeterUpdate(&meter, silence, 2, 2.5);
    CHECK_NEAR(meter.hold_db, expected_full - 12.0, 1e-6);
    MeterUpdate(&meter, silence, 2, 3.0);
    CHECK_NEAR(meter.hold_db, expected_full - 24.0, 1e-6);
    CHECK_NEAR(meter.max_db, expected_full, 1e-9);

    /* Ниже floor_db удержание не опускается. */
    MeterUpdate(&meter, silence, 2, 5.0);
    CHECK(meter.hold_db == config.floor_db);

    /* Сигнал ниже удержания не сбрасывает таймер. */
    MeterInit(&meter, &config);
    MeterUpdate(&meter, full, 1, 0.0);
    MeterUpdate(&meter, half, 2, 1.0);
    CHECK_NEAR(meter.hold_db, expected_full, 1e-9);
    MeterUpdate(&meter, silence, 2, 1.4);
    CHECK_NEAR(meter.hold_db, expected_full, 1e-9);

    CHECK(MeterPeakMagnitude(full, 1) == 32767u);
    CHECK(MeterPeakMagnitude(minimum, 1) == 32768u);
    CHECK(MeterPeakMagnitude(minimum, 0) == 0u);
    CHECK(isinf(MeterDbfsFromMagnitude(0u)) &&
          MeterDbfsFromMagnitude(0u) < 0.0);

    MeterInit(&meter, &config);
    MeterUpdatePeak(&meter, 32767u, 30, 5.0);
    CHECK_NEAR(meter.peak_db, expected_full, 1e-9);

    /* Столбик идёт с ограниченной скоростью, точный пик остаётся сырым. */
    MeterInit(&meter, &config);
    MeterUpdate(&meter, full, 1, 0.0);
    CHECK_NEAR(meter.peak_db, expected_full, 1e-9);
    CHECK_NEAR(meter.bar_db, config.floor_db, 1e-9);
    MeterUpdate(&meter, full, 1, 0.1);
    CHECK_NEAR(meter.peak_db, expected_full, 1e-9);
    CHECK_NEAR(meter.bar_db,
               config.floor_db + config.bar_attack_db_per_s * 0.1, 1e-6);
    MeterUpdate(&meter, full, 1, 0.8);
    CHECK_NEAR(meter.bar_db, expected_full, 1e-6);
    MeterUpdate(&meter, silence, 2, 0.9);
    CHECK_NEAR(meter.bar_db,
               expected_full - config.bar_release_db_per_s * 0.1, 1e-6);
    MeterUpdate(&meter, silence, 2, 10.0);
    CHECK_NEAR(meter.bar_db, config.floor_db, 1e-9);

    MeterReset(&meter);
    CHECK(isinf(meter.peak_db));
    CHECK(meter.hold_db == config.floor_db);
    CHECK(meter.bar_db == config.floor_db);
    CHECK(!meter.clip_seen);

    MeterFormatDbfs(text, sizeof text, -INFINITY);
    CHECK(strstr(text, "-inf dBFS") != NULL);
    MeterFormatDbfs(text, sizeof text, -6.0206);
    CHECK(strcmp(text, " -6.0 dBFS") == 0);
    MeterFormatDbfs(text, sizeof text, 0.0);
    CHECK(strcmp(text, "  0.0 dBFS") == 0);
}

static void TestHistory(void) {
    History history;
    History ring;
    size_t i;

    HistoryInit(&history, 0.1);
    CHECK(HistoryCount(&history) == 0);
    CHECK(isinf(HistoryGet(&history, 0)));

    HistoryAdd(&history, -10.0, 0.0);
    CHECK(HistoryCount(&history) == 0);
    HistoryAdd(&history, -20.0, 0.05);
    CHECK(HistoryCount(&history) == 0);
    HistoryAdd(&history, -15.0, 0.1);
    CHECK(HistoryCount(&history) == 1);
    CHECK(HistoryGet(&history, 0) == -10.0);
    HistoryAdd(&history, -50.0, 0.15);
    HistoryAdd(&history, -5.0, 0.2);
    CHECK(HistoryCount(&history) == 2);
    CHECK(HistoryGet(&history, 0) == -10.0);
    CHECK(HistoryGet(&history, 1) == -15.0);
    HistoryAdd(&history, -25.0, 0.3);
    CHECK(HistoryCount(&history) == 3);
    CHECK(HistoryGet(&history, 0) == -10.0);
    CHECK(HistoryGet(&history, 1) == -15.0);
    CHECK(HistoryGet(&history, 2) == -5.0);
    CHECK(isinf(HistoryGet(&history, 3)));

    /* Кольцевой буфер: после переполнения хранится 512 последних значений. */
    HistoryInit(&ring, 0.1);
    for (i = 0; i < 520; i++) {
        HistoryAdd(&ring, (double) i, (double) i * 0.1);
    }
    CHECK(HistoryCount(&ring) == HISTORY_MAX);
    CHECK(HistoryGet(&ring, 0) == 7.0);
    CHECK(HistoryGet(&ring, HISTORY_MAX - 1) == 518.0);
}

static void TestRender(void) {
    MeterConfig config;
    Meter meter;
    History history;
    RenderView view;
    int16_t half[] = {16384, -16384};
    int16_t full[] = {32767};
    int fill;

    MeterDefaultConfig(&config);
    MeterInit(&meter, &config);
    HistoryInit(&history, 0.1);
    MeterUpdate(&meter, half, 2, 0.0);
    HistoryAdd(&history, meter.peak_db, 0.0);

    view.meter = &meter;
    view.history = &history;
    view.source_label = "RAW";
    view.sample_rate = 48000;
    view.fps = 30;

    /* История ещё не накопила интервал: добавляем следующее окно. */
    MeterUpdate(&meter, half, 2, 0.2);
    HistoryAdd(&history, meter.peak_db, 0.2);
    /* Проверяем вёрстку шкалы с известным положением столбика. */
    meter.bar_db = meter.peak_db;

    SetFrame(60, 18, 0, 0);
    RenderScreen(&view);
    CHECK(FrameW() == 60 && FrameH() == 18);
    CHECK(RowContains(1, "PEAK DETECTOR"));
    CHECK(RowContains(1, "RAW  48.0 kHz  mono  S16LE"));
    CHECK(RowContains(3, "PEAK/HOLD ["));
    CHECK(pic[3][57] == ']');
    CHECK(RowContains(4, "PEAK"));
    CHECK(RowContains(4, "HOLD"));
    CHECK(CountSubstring(pic[4], "-6.0 dBFS") == 2);
    CHECK(RowContains(6, "PEAK HISTORY"));
    CHECK(RowContains(6, "window 4.8 s"));
    CHECK(RowContains(7, "0 dB"));
    CHECK(RowContains(14, "-60 dB"));
    CHECK(RowContains(15, "CLIP: NO"));
    CHECK(RowContains(16, "Ctrl+C exit   | = HOLD (1.5 s)   floor -60 dBFS   30 fps"));
    CHECK(CountCharInRect(10, 57, 7, 14, '#') > 0);

    /*
     * Ширина шкалы при кадре 60: 60 - 16 = 44.
     * При равных PEAK и HOLD маркер рисуется поверх последней клетки:
     * -6.02 dBFS -> 40 клеток, из них 39 '#' и один '|'.
     */
    fill = (int) ceil(((-6.020599913279624 + 60.0) / 60.0) * 44.0);
    CHECK(CountCharInRow(3, 13, 56, '#') == fill - 1);
    CHECK(CountCharInRow(3, 13, 56, '.') == 44 - fill);
    CHECK(CountCharInRow(3, 13, 56, '|') == 1);
    CHECK(pic[3][13 + fill - 1] == '|');

    /* Полная шкала: 43 '#', последняя клетка — маркер HOLD; CLIP горит. */
    MeterInit(&meter, &config);
    HistoryInit(&history, 0.1);
    MeterUpdate(&meter, full, 1, 0.0);
    HistoryAdd(&history, meter.peak_db, 0.0);
    meter.bar_db = meter.peak_db;
    RenderScreen(&view);
    CHECK(CountCharInRow(3, 13, 56, '#') == 43);
    CHECK(CountCharInRow(3, 13, 56, '.') == 0);
    CHECK(CountCharInRow(3, 13, 56, '|') == 1);
    CHECK(pic[3][56] == '|');
    CHECK(RowContains(15, "CLIP: YES"));
    CHECK(CountSubstring(pic[4], "0.0 dBFS") == 2);

    /* HOLD выше PEAK: маркер стоит правее заполненной части шкалы. */
    MeterInit(&meter, &config);
    HistoryInit(&history, 0.1);
    MeterUpdate(&meter, full, 1, 0.0);
    MeterUpdate(&meter, half, 2, 0.1);
    HistoryAdd(&history, meter.peak_db, 0.2);
    meter.bar_db = meter.peak_db;
    RenderScreen(&view);
    CHECK(CountCharInRow(3, 13, 56, '#') == fill);
    CHECK(CountCharInRow(3, 13, 56, '.') == 44 - fill - 1);
    CHECK(CountCharInRow(3, 13, 56, '|') == 1);
    CHECK(pic[3][56] == '|');
    CHECK(CountSubstring(pic[4], "-6.0 dBFS") == 1);
    CHECK(CountSubstring(pic[4], "0.0 dBFS") == 1);

    /* Кадр может быть максимального размера. */
    SetFrame(96, 30, 0, 0);
    RenderScreen(&view);
    CHECK(FrameW() == 96 && FrameH() == 30);
    CHECK(RowContains(1, "PEAK DETECTOR"));
    CHECK(pic[0][0] == '#' && pic[29][95] == '#');

    /* Слишком маленький кадр просто очищается: рамка остаётся целой. */
    SetFrame(20, 10, 0, 0);
    RenderScreen(&view);
    CHECK(pic[0][0] == '#');

    /* NULL-представление не должно ломать InitFrame. */
    SetFrame(60, 18, 0, 0);
    RenderScreen(NULL);
    CHECK(pic[0][0] == '#' && pic[17][59] == '#');

    /* Максимальная подпись источника не наезжает на заголовок. */
    view.source_label = "123456789012345678";
    RenderScreen(&view);
    CHECK(RowContains(1, "123456789012345678"));
    CHECK(strncmp(&pic[1][2], "PEAK DETECTOR", 13) == 0);
    CHECK(pic[1][15] == ' ');
    CHECK(pic[1][16] == ' ');
}

static void TestSources(void) {
    static const char cards_text[] =
        " 0 [HDMI           ]: HDA-Intel - HDA ATI HDMI\n"
        "                      HDA ATI HDMI at 0x42d60000 irq 137\n"
        " 1 [Device         ]: USB-Audio - USB Audio Device\n"
        " 2 [PCH            ]: HDA-Intel - HDA Intel PCH\n";
    static const char pcm_text[] =
        "00-03: HDMI 0 : HDMI 0 : playback 1\n"
        "02-02: ALC897 Alt Analog : ALC897 Alt Analog : capture 1\n"
        "01-00: USB Audio : USB Audio : playback 1 : capture 1\n"
        "02-00: ALC897 Analog : ALC897 Analog : playback 1 : capture 1\n"
        "02-03: HDMI 0 : HDMI 0 : playback 1\n";
    static const char cards_long[] =
        " 3 [LongCard       ]: Vendor - Card Three\n";
    static const char pcm_long[] =
        "03-00: VeryLongPcmDeviceName1234567890 : X : capture 1\n";
    SourceList list;
    char error[128];
    FILE *capture;
    char buffer[2048];
    size_t length;
    size_t i;

    CHECK(SourcesParse(cards_text, pcm_text, &list, error, sizeof error) == 0);
    CHECK(list.count == 3);
    CHECK(list.items[0].card == 1 && list.items[0].device == 0);
    CHECK(strcmp(list.items[0].id, "plughw:1,0") == 0);
    CHECK(strcmp(list.items[0].name,
                 "USB Audio Device - USB Audio") == 0);
    CHECK(strcmp(list.items[0].short_name, "USB Audio") == 0);
    CHECK(!list.items[0].busy);
    CHECK(list.items[1].card == 2 && list.items[1].device == 0);
    CHECK(strcmp(list.items[1].id, "plughw:2,0") == 0);
    CHECK(strcmp(list.items[1].name,
                 "HDA Intel PCH - ALC897 Analog") == 0);
    CHECK(strcmp(list.items[1].short_name, "ALC897 Analog") == 0);
    CHECK(list.items[2].card == 2 && list.items[2].device == 2);
    CHECK(strcmp(list.items[2].id, "plughw:2,2") == 0);
    CHECK(strcmp(list.items[2].short_name, "ALC897 Alt Analog") == 0);

    /* Печать списка: default, устройства, пометка занятого. */
    list.items[0].busy = true;
    capture = tmpfile();
    CHECK(capture != NULL);
    if (capture != NULL) {
        SourcesPrint(capture, &list);
        rewind(capture);
        length = fread(buffer, 1, sizeof buffer - 1, capture);
        buffer[length] = '\0';
        fclose(capture);
        CHECK(strstr(buffer, "default") != NULL);
        CHECK(strstr(buffer, "system") != NULL);
        CHECK(strstr(buffer, "PipeWire monitor") != NULL);
        CHECK(strstr(buffer, "plughw:1,0") != NULL);
        CHECK(strstr(buffer,
                     "USB Audio Device - USB Audio [занято]") != NULL);
        CHECK(strstr(buffer,
                     "HDA Intel PCH - ALC897 Analog") != NULL);
    }

    CHECK(SourcesParse(cards_text,
                       "00-03: HDMI 0 : HDMI 0 : playback 1\n",
                       &list, error, sizeof error) == 0);
    CHECK(list.count == 0);
    CHECK(SourcesParse(NULL, pcm_text, &list, error, sizeof error) != 0);

    CHECK(SourcesParse(cards_long, pcm_long, &list, error, sizeof error) == 0);
    CHECK(list.count == 1);
    CHECK(strlen(list.items[0].short_name) == 18);
    for (i = 0; i < strlen(list.items[0].short_name); i++) {
        unsigned char ch = (unsigned char) list.items[0].short_name[i];

        CHECK(ch >= 0x20 && ch <= 0x7e);
    }
}

static void CheckMenuChoice(const SourceList *list, const char *input,
                            unsigned int expected, const char *must_contain) {
    FILE *in = tmpfile();
    FILE *out = tmpfile();
    unsigned int choice = 9999u;
    char error[128];
    char output[4096];
    size_t got;

    CHECK(in != NULL && out != NULL);
    if (in == NULL || out == NULL) {
        if (in != NULL) {
            fclose(in);
        }
        if (out != NULL) {
            fclose(out);
        }
        return;
    }

    CHECK(fputs(input, in) >= 0);
    rewind(in);
    CHECK(SourcesChoose(list, in, out, &choice, error, sizeof error) == 0);
    CHECK(choice == expected);
    CHECK(fflush(out) == 0);
    rewind(out);
    got = fread(output, 1, sizeof output - 1, out);
    output[got] = '\0';
    if (must_contain != NULL) {
        CHECK(strstr(output, must_contain) != NULL);
    }
    fclose(in);
    fclose(out);
}

static void TestSourcesSelect(void) {
    SourceList list;
    const char *device_id = NULL;
    const char *label = NULL;
    char error[128];

    memset(&list, 0, sizeof list);
    list.count = 2;
    (void) snprintf(list.items[0].id, sizeof list.items[0].id, "%s",
                    "plughw:1,0");
    (void) snprintf(list.items[0].name, sizeof list.items[0].name, "%s",
                    "USB Audio Device - USB Audio");
    (void) snprintf(list.items[0].short_name,
                    sizeof list.items[0].short_name, "%s", "USB Audio");
    list.items[0].busy = true;
    (void) snprintf(list.items[1].id, sizeof list.items[1].id, "%s",
                    "plughw:2,0");
    (void) snprintf(list.items[1].name, sizeof list.items[1].name, "%s",
                    "HDA Intel PCH - ALC897 Analog");
    (void) snprintf(list.items[1].short_name,
                    sizeof list.items[1].short_name, "%s", "ALC897 Analog");

    CHECK(SourcesSelect(&list, 0, &device_id, &label, error,
                        sizeof error) == SOURCE_SELECT_OK);
    CHECK(strcmp(device_id, "default") == 0);
    CHECK(strcmp(label, "default") == 0);
    CHECK(SourcesSelect(&list, 1, &device_id, &label, error,
                        sizeof error) == SOURCE_SELECT_BUSY);
    CHECK(strstr(error, "занят") != NULL);
    CHECK(SourcesSelect(&list, 2, &device_id, &label, error,
                        sizeof error) == SOURCE_SELECT_OK);
    CHECK(strcmp(device_id, "plughw:2,0") == 0);
    CHECK(strcmp(label, "ALC897 Analog") == 0);
    CHECK(SourcesSelect(&list, 3, &device_id, &label, error,
                        sizeof error) == SOURCE_SELECT_INVALID);
    CHECK(strstr(error, "нет источника") != NULL);

    CheckMenuChoice(&list, "1\n2\n", 2, "занят");
    CheckMenuChoice(&list, "abc\n\n", 0, "Неверный номер");
    CheckMenuChoice(&list, "3\n\n", 0, "нет источника");
    CheckMenuChoice(&list, "\n", 0, "default");
    CheckMenuChoice(&list, "", 0, "default");
    CheckMenuChoice(&list, "s\n", SOURCE_SYSTEM_INDEX, "PipeWire monitor");
    CheckMenuChoice(&list, "SYSTEM\n", SOURCE_SYSTEM_INDEX,
                    "PipeWire monitor");
}

int main(void) {
    TestAudioFile();
    TestAudioMonitor();
    TestSources();
    TestSourcesSelect();
    TestFrame();
    TestDrawObj();
    TestMeter();
    TestHistory();
    TestRender();

    if (failures == 0) {
        printf("OK: все тесты пройдены\n");
        return EXIT_SUCCESS;
    }
    fprintf(stderr, "FAILED: %d проверок\n", failures);
    return EXIT_FAILURE;
}
