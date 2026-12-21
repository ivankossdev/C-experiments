#include <errno.h>
#include <limits.h>
#include <poll.h>
#include <signal.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <unistd.h>

#include "audio.h"
#include "frame.h"
#include "history.h"
#include "meter.h"
#include "render.h"
#include "sources.h"
#include "terminal.h"

#define TARGET_FPS 30u
#define HISTORY_INTERVAL 0.1
#define READ_CHUNK 1024u

typedef struct {
    const char *device;
    bool device_set;
    const char *raw_path;
    bool source_set;
    bool source_system;
    unsigned int source_index;
    bool list_only;
    unsigned int rate;
} Options;

static int g_layout_ok;

static void PrintUsage(FILE *out, const char *program) {
    fprintf(out,
            "Использование:\n"
            "  %s [--device УСТРОЙСТВО] [--rate ГЦ]\n"
            "  %s [--source НОМЕР|system] [--rate ГЦ]\n"
            "  %s --raw ФАЙЛ [--rate ГЦ]\n"
            "  %s --list\n"
            "\n"
            "Пиковый детектор звука: S16_LE, моно, 30 кадров/с.\n"
            "\n"
            "  -d, --device УСТРОЙСТВО  ALSA-устройство для arecord (по умолчанию default)\n"
            "      --source ЗНАЧЕНИЕ   0 — default (обычно микрофон), 1..N — устройство,\n"
            "                          system — системный звук (то, что играет)\n"
            "      --list              показать доступные источники звука и выйти\n"
            "  -r, --rate ГЦ           частота дискретизации, %u..%u (по умолчанию 48000)\n"
            "      --raw ФАЙЛ          читать готовый raw-файл S16_LE mono\n"
            "  -h, --help              показать эту справку\n"
            "\n"
            "Без --source, --device и --raw при запуске показывается меню выбора источника.\n"
            "Управление: Ctrl+C — выход, Ctrl+Z — пауза, изменение размера окна\n"
            "подхватывается сразу.\n",
            program, program, program, program, AUDIO_RATE_MIN, AUDIO_RATE_MAX);
}

static int ParseRate(const char *text, unsigned int *rate) {
    char *end = NULL;
    unsigned long value;

    if (text == NULL || text[0] == '\0') {
        return -1;
    }
    errno = 0;
    value = strtoul(text, &end, 10);
    if (end == text || *end != '\0' || errno != 0 ||
        value < AUDIO_RATE_MIN || value > AUDIO_RATE_MAX) {
        return -1;
    }
    *rate = (unsigned int) value;
    return 0;
}

static int ParseSourceIndex(const char *text, unsigned int *index) {
    char *end = NULL;
    unsigned long value;

    if (text == NULL || text[0] < '0' || text[0] > '9') {
        return -1;
    }
    errno = 0;
    value = strtoul(text, &end, 10);
    if (end == text || *end != '\0' || errno != 0 || value > SOURCES_MAX) {
        return -1;
    }
    *index = (unsigned int) value;
    return 0;
}

static int ParseSourceArgument(const char *text, bool *system,
                               unsigned int *index) {
    if (text == NULL) {
        return -1;
    }
    if (strcasecmp(text, "s") == 0 || strcasecmp(text, "system") == 0) {
        *system = true;
        *index = 0;
        return 0;
    }
    *system = false;
    return ParseSourceIndex(text, index);
}

/* 1 — показана справка, 0 — успех, -1 — ошибка аргументов. */
static int ParseOptions(int argc, char **argv, Options *options) {
    int i;

    for (i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "-h") == 0 || strcmp(arg, "--help") == 0) {
            PrintUsage(stdout, argv[0]);
            return 1;
        }
        if (strcmp(arg, "-d") == 0 || strcmp(arg, "--device") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "app: для %s нужно значение\n", arg);
                PrintUsage(stderr, argv[0]);
                return -1;
            }
            options->device = argv[++i];
            options->device_set = true;
            continue;
        }
        if (strcmp(arg, "-r") == 0 || strcmp(arg, "--rate") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "app: для %s нужно значение\n", arg);
                PrintUsage(stderr, argv[0]);
                return -1;
            }
            if (ParseRate(argv[++i], &options->rate) != 0) {
                fprintf(stderr, "app: неверная частота \"%s\" (нужно %u..%u)\n",
                        argv[i], AUDIO_RATE_MIN, AUDIO_RATE_MAX);
                return -1;
            }
            continue;
        }
        if (strcmp(arg, "--source") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "app: для --source нужен номер или system\n");
                PrintUsage(stderr, argv[0]);
                return -1;
            }
            if (ParseSourceArgument(argv[++i], &options->source_system,
                                    &options->source_index) != 0) {
                fprintf(stderr, "app: неверный источник \"%s\"\n", argv[i]);
                return -1;
            }
            options->source_set = true;
            continue;
        }
        if (strcmp(arg, "--raw") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "app: для --raw нужен файл\n");
                PrintUsage(stderr, argv[0]);
                return -1;
            }
            options->raw_path = argv[++i];
            continue;
        }
        if (strcmp(arg, "--list") == 0) {
            options->list_only = true;
            continue;
        }

        fprintf(stderr, "app: неизвестный аргумент \"%s\"\n", arg);
        PrintUsage(stderr, argv[0]);
        return -1;
    }

    if (options->device_set && options->raw_path != NULL) {
        fprintf(stderr, "app: --device и --raw нельзя использовать вместе\n");
        return -1;
    }
    if (options->source_set && options->device_set) {
        fprintf(stderr, "app: --source и --device нельзя использовать вместе\n");
        return -1;
    }
    if (options->source_set && options->raw_path != NULL) {
        fprintf(stderr, "app: --source и --raw нельзя использовать вместе\n");
        return -1;
    }
    if (options->list_only &&
        (options->device_set || options->source_set ||
         options->raw_path != NULL)) {
        fprintf(stderr,
                "app: --list нельзя использовать вместе с --device, --source или --raw\n");
        return -1;
    }
    if (options->raw_path != NULL && options->raw_path[0] == '\0') {
        fprintf(stderr, "app: пустой путь к raw-файлу\n");
        return -1;
    }
    if (options->device[0] == '\0') {
        fprintf(stderr, "app: пустое имя устройства\n");
        return -1;
    }

    return 0;
}

static uint64_t NowNs(void) {
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        return 0;
    }
    return (uint64_t) ts.tv_sec * 1000000000ULL + (uint64_t) ts.tv_nsec;
}

static double NsToSeconds(uint64_t nanoseconds) {
    return (double) nanoseconds / 1000000000.0;
}

static int MillisUntil(uint64_t deadline_ns) {
    uint64_t now = NowNs();
    uint64_t remaining;
    uint64_t milliseconds;

    if (deadline_ns <= now) {
        return 0;
    }
    remaining = deadline_ns - now;
    milliseconds = (remaining + 999999ULL) / 1000000ULL;
    if (milliseconds > (uint64_t) INT_MAX) {
        return INT_MAX;
    }
    return (int) milliseconds;
}

static void SleepUntilNs(uint64_t deadline_ns) {
    struct timespec deadline;
    int result;

    deadline.tv_sec = (time_t) (deadline_ns / 1000000000ULL);
    deadline.tv_nsec = (long) (deadline_ns % 1000000000ULL);

    do {
        result = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &deadline,
                                 NULL);
    } while (result == EINTR && !g_stop_requested && !g_resize_requested &&
             !g_suspend_requested);
}

static size_t NextFileBudget(double *credit, unsigned int rate,
                             unsigned int fps) {
    size_t budget;

    *credit += (double) rate / (double) fps;
    if (*credit < 0.0) {
        *credit = 0.0;
    }
    budget = (size_t) *credit;
    *credit -= (double) budget;
    return budget;
}

/* Подбирает и центрирует кадр; при слишком маленьком окне показывает подсказку. */
static void ApplyLayout(void) {
    int cols = 80;
    int rows = 24;
    int width;
    int height;
    int left;
    int top;

    (void) TerminalSize(&cols, &rows);

    if (cols < FRAME_MIN_W || rows < FRAME_MIN_H) {
        TerminalClear();
        printf("PEAK DETECTOR: window too small\n");
        printf("need at least %dx%d, now %dx%d\n", FRAME_MIN_W, FRAME_MIN_H,
               cols, rows);
        (void) fflush(stdout);
        g_layout_ok = 0;
        return;
    }

    width = cols < FRAME_MAX_W ? cols : FRAME_MAX_W;
    height = rows < FRAME_MAX_H ? rows : FRAME_MAX_H;
    left = (cols - width) / 2;
    top = (rows - height) / 2;

    SetFrame(width, height, left, top);
    TerminalClear();
    g_layout_ok = 1;
}

static void PrintCaptureError(const Audio *audio) {
    fprintf(stderr, "app: захват звука неожиданно остановился\n");
    if (audio->child_error_len > 0) {
        fprintf(stderr, "%s", audio->child_error);
        if (audio->child_error[audio->child_error_len - 1] != '\n') {
            fputc('\n', stderr);
        }
    } else if (audio->read_errno != 0) {
        fprintf(stderr, "app: %s\n", strerror(audio->read_errno));
    } else {
        fprintf(stderr, "app: процесс захвата завершился с кодом %d\n",
                audio->exit_code);
    }
}

int main(int argc, char **argv) {
    Options options;
    MeterConfig config;
    Meter meter;
    History history;
    RenderView view;
    Audio audio;
    SourceList sources;
    const char *source_device = NULL;
    const char *source_label = NULL;
    bool use_system_audio = false;
    char error[256];
    bool file_source;
    bool source_eof = false;
    bool read_failed = false;
    bool stopped_by_signal;
    uint64_t frame_ns;
    uint64_t frame_deadline;
    unsigned int window_peak = 0;
    size_t window_samples = 0;
    size_t file_budget = 0;
    double file_credit = 0.0;
    int16_t samples[READ_CHUNK];
    unsigned int sample_rate;
    int result;
    int exit_code = 0;

    memset(&options, 0, sizeof options);
    options.device = "default";
    options.rate = 48000;

    result = ParseOptions(argc, argv, &options);
    if (result == 1) {
        return EXIT_SUCCESS;
    }
    if (result < 0) {
        return 2;
    }

    if (options.list_only) {
        if (SourcesLoad(&sources, error, sizeof error) != 0) {
            fprintf(stderr, "app: не удалось получить список источников: %s\n",
                    error);
            return EXIT_FAILURE;
        }
        SourcesPrint(stdout, &sources);
        return EXIT_SUCCESS;
    }

    if (!isatty(STDOUT_FILENO)) {
        fprintf(stderr, "app: нужен терминал (stdout не tty)\n");
        return EXIT_FAILURE;
    }

    if (options.raw_path != NULL) {
        source_label = "RAW";
    } else if (options.source_set) {
        if (options.source_system) {
            use_system_audio = true;
            source_label = SOURCE_SYSTEM_LABEL;
        } else if (options.source_index == 0) {
            source_device = SOURCE_DEFAULT_ID;
            source_label = SOURCE_DEFAULT_ID;
        } else {
            SourceSelectResult selected;

            if (SourcesLoad(&sources, error, sizeof error) != 0) {
                fprintf(stderr,
                        "app: не удалось получить список источников: %s\n",
                        error);
                return EXIT_FAILURE;
            }
            selected = SourcesSelect(&sources, options.source_index,
                                     &source_device, &source_label, error,
                                     sizeof error);
            if (selected != SOURCE_SELECT_OK) {
                fprintf(stderr, "app: %s\n", error);
                return selected == SOURCE_SELECT_BUSY ? EXIT_FAILURE : 2;
            }
        }
    } else if (options.device_set) {
        source_device = options.device;
        source_label = "ALSA";
    } else if (isatty(STDIN_FILENO)) {
        unsigned int choice;
        SourceSelectResult selected;

        if (SourcesLoad(&sources, error, sizeof error) != 0) {
            fprintf(stderr, "app: не удалось получить список источников: %s\n",
                    error);
            return EXIT_FAILURE;
        }
        if (SourcesChoose(&sources, stdin, stdout, &choice, error,
                          sizeof error) != 0) {
            fprintf(stderr, "app: %s\n", error);
            return EXIT_FAILURE;
        }
        if (choice == SOURCE_SYSTEM_INDEX) {
            use_system_audio = true;
            source_label = SOURCE_SYSTEM_LABEL;
        } else {
            selected = SourcesSelect(&sources, choice, &source_device,
                                     &source_label, error, sizeof error);
            if (selected != SOURCE_SELECT_OK) {
                fprintf(stderr, "app: %s\n", error);
                return selected == SOURCE_SELECT_BUSY ? EXIT_FAILURE : 2;
            }
        }
    } else {
        source_device = SOURCE_DEFAULT_ID;
        source_label = SOURCE_DEFAULT_ID;
    }

    if (TerminalInstallSignals() != 0) {
        fprintf(stderr, "app: не удалось установить обработчики сигналов: %s\n",
                strerror(errno));
        return EXIT_FAILURE;
    }

    if (options.raw_path != NULL) {
        result = AudioFileOpen(&audio, options.raw_path, options.rate, error,
                               sizeof error);
    } else if (use_system_audio) {
        result = AudioMonitorOpen(&audio, AUDIO_PIPEWIRE_DEFAULT_SINK,
                                  options.rate, error, sizeof error);
    } else {
        result = AudioCaptureOpen(&audio, source_device, options.rate, error,
                                  sizeof error);
    }
    if (result != 0) {
        fprintf(stderr, "app: не удалось открыть источник звука: %s\n", error);
        return EXIT_FAILURE;
    }

    if (g_stop_requested) {
        AudioClose(&audio);
        return EXIT_SUCCESS;
    }

    sample_rate = audio.rate;
    file_source = audio.source == AUDIO_SOURCE_FILE;

    MeterDefaultConfig(&config);
    MeterInit(&meter, &config);
    HistoryInit(&history, HISTORY_INTERVAL);
    view.meter = &meter;
    view.history = &history;
    view.source_label = source_label;
    view.sample_rate = sample_rate;
    view.fps = TARGET_FPS;

    frame_ns = 1000000000ULL / TARGET_FPS;
    frame_deadline = NowNs(); /* первый кадр рисуем сразу */

    TerminalEnter();
    ApplyLayout();

    for (;;) {
        if (g_stop_requested) {
            break;
        }

        if (g_suspend_requested) {
            g_suspend_requested = 0;
            TerminalLeave();
            if (audio.pid > 0) {
                (void) kill(audio.pid, SIGSTOP);
            }
            (void) raise(SIGSTOP);
            if (g_stop_requested) {
                continue;
            }
            if (audio.pid > 0) {
                (void) kill(audio.pid, SIGCONT);
            }
            TerminalEnter();
            g_resize_requested = 0;
            ApplyLayout();
            window_peak = 0;
            window_samples = 0;
            file_credit = 0.0;
            file_budget = 0;
            if (file_source) {
                file_budget = NextFileBudget(&file_credit, sample_rate,
                                             TARGET_FPS);
            }
            frame_deadline = NowNs() + frame_ns;
            continue;
        }

        if (g_resize_requested) {
            g_resize_requested = 0;
            ApplyLayout();
        }

        if (!file_source) {
            AudioDrainErrors(&audio);
        }

        if (NowNs() >= frame_deadline) {
            uint64_t now_ns = NowNs();
            double now_seconds = NsToSeconds(now_ns);
            uint64_t after;

            MeterUpdatePeak(&meter, window_peak, window_samples, now_seconds);
            HistoryAdd(&history, meter.peak_db, now_seconds);

            if (g_layout_ok) {
                RenderScreen(&view);
                DrawObj();
                (void) fflush(stdout);
            }

            window_peak = 0;
            window_samples = 0;

            if (source_eof) {
                break;
            }

            after = NowNs();
            frame_deadline += frame_ns;
            if (frame_deadline <= after) {
                frame_deadline = after + frame_ns;
            }
            if (file_source) {
                file_budget = NextFileBudget(&file_credit, sample_rate,
                                             TARGET_FPS);
            }
            continue;
        }

        if (file_source) {
            if (g_layout_ok) {
                while (file_budget > 0 && !source_eof) {
                    size_t want = file_budget;
                    long got;

                    if (want > READ_CHUNK) {
                        want = READ_CHUNK;
                    }
                    got = AudioRead(&audio, samples, want);
                    if (got > 0) {
                        unsigned int magnitude = MeterPeakMagnitude(
                            samples, (size_t) got);

                        if (magnitude > window_peak) {
                            window_peak = magnitude;
                        }
                        window_samples += (size_t) got;
                        file_budget -= (size_t) got;
                    } else if (got == 0) {
                        break;
                    } else if (got == -1) {
                        source_eof = true;
                    } else {
                        read_failed = true;
                        source_eof = true;
                    }
                }
            }

            if (source_eof) {
                frame_deadline = NowNs();
                continue;
            }
            if (!g_stop_requested && !g_resize_requested &&
                !g_suspend_requested) {
                SleepUntilNs(frame_deadline);
            }
            continue;
        }

        {
            struct pollfd pfd;
            int poll_result;
            int timeout_ms = MillisUntil(frame_deadline);

            if (timeout_ms <= 0) {
                continue;
            }
            pfd.fd = audio.fd;
            pfd.events = POLLIN;
            pfd.revents = 0;
            poll_result = poll(&pfd, 1, timeout_ms);
            if (poll_result < 0) {
                if (errno == EINTR) {
                    continue;
                }
                audio.read_errno = errno;
                read_failed = true;
                source_eof = true;
                frame_deadline = NowNs();
                continue;
            }
            if (poll_result == 0) {
                continue;
            }

            if ((pfd.revents & (POLLIN | POLLHUP | POLLERR | POLLNVAL)) != 0) {
                for (;;) {
                    long got = AudioRead(&audio, samples, READ_CHUNK);

                    if (got > 0) {
                        unsigned int magnitude = MeterPeakMagnitude(
                            samples, (size_t) got);

                        if (magnitude > window_peak) {
                            window_peak = magnitude;
                        }
                        window_samples += (size_t) got;
                    } else if (got == 0) {
                        break;
                    } else if (got == -1) {
                        source_eof = true;
                        break;
                    } else {
                        read_failed = true;
                        source_eof = true;
                        break;
                    }
                }
            }
            if (source_eof) {
                frame_deadline = NowNs();
            }
        }
    }

    stopped_by_signal = g_stop_requested != 0;
    TerminalLeave();

    if (!file_source) {
        AudioDrainErrors(&audio);
    }
    AudioClose(&audio);

    if (!stopped_by_signal) {
        if (!file_source && (source_eof || read_failed)) {
            PrintCaptureError(&audio);
            exit_code = EXIT_FAILURE;
        } else if (file_source && read_failed) {
            if (audio.read_errno != 0) {
                fprintf(stderr, "app: ошибка чтения raw-файла: %s\n",
                        strerror(audio.read_errno));
            } else {
                fprintf(stderr, "app: ошибка чтения raw-файла\n");
            }
            exit_code = EXIT_FAILURE;
        }
    }

    return exit_code;
}
