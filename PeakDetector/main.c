#include <errno.h>
#include <inttypes.h>
#include <poll.h>
#include <signal.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "audio.h"

#define READ_CHUNK 1024u

typedef struct {
    const char *device;
    bool device_set;
    const char *raw_path;
    unsigned int rate;
} Options;

static volatile sig_atomic_t g_stop_requested;

static void PrintUsage(FILE *out, const char *program) {
    fprintf(out,
            "Использование:\n"
            "  %s [--device УСТРОЙСТВО] [--rate ГЦ]\n"
            "  %s --raw ФАЙЛ [--rate ГЦ]\n"
            "\n"
            "Чтение S16_LE mono и подсчёт полученных отсчётов.\n"
            "\n"
            "  -d, --device УСТРОЙСТВО  ALSA-устройство для arecord (по умолчанию default)\n"
            "  -r, --rate ГЦ           частота дискретизации, %u..%u (по умолчанию 48000)\n"
            "      --raw ФАЙЛ          читать готовый raw-файл S16_LE mono\n"
            "  -h, --help              показать эту справку\n"
            "\n"
            "Во время захвата Ctrl+C останавливает чтение и печатает итог.\n"
            "Коды выхода: 0 — успех, 1 — ошибка источника, 2 — неверные аргументы.\n",
            program, program, AUDIO_RATE_MIN, AUDIO_RATE_MAX);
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
        if (strcmp(arg, "--raw") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "app: для --raw нужен файл\n");
                PrintUsage(stderr, argv[0]);
                return -1;
            }
            options->raw_path = argv[++i];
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

static void OnTerminate(int signal_number) {
    (void) signal_number;
    g_stop_requested = 1;
}

static int InstallSignalHandlers(void) {
    static const int terminating[] = {SIGINT, SIGTERM, SIGHUP, SIGQUIT};
    struct sigaction action;
    size_t i;

    memset(&action, 0, sizeof action);
    if (sigemptyset(&action.sa_mask) != 0) {
        return -1;
    }
    action.sa_flags = 0;
    action.sa_handler = OnTerminate;

    for (i = 0; i < sizeof terminating / sizeof terminating[0]; i++) {
        if (sigaction(terminating[i], &action, NULL) != 0) {
            return -1;
        }
    }
    return 0;
}

static void PrintSummary(uint64_t total_samples, unsigned int rate) {
    printf("Получено %" PRIu64 " отсчётов (%.2f с при %u Гц).\n",
           total_samples, (double) total_samples / (double) rate, rate);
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
        fprintf(stderr, "app: arecord завершился с кодом %d\n",
                audio->exit_code);
    }
}

static int RunRaw(const char *path, unsigned int rate) {
    Audio audio;
    char error[256];
    int16_t buffer[READ_CHUNK];
    uint64_t total_samples = 0;
    int read_failed = 0;
    int read_errno = 0;

    if (AudioFileOpen(&audio, path, rate, error, sizeof error) != 0) {
        fprintf(stderr, "app: не удалось открыть raw-файл: %s\n", error);
        return EXIT_FAILURE;
    }

    for (;;) {
        long got;

        if (g_stop_requested) {
            break;
        }
        got = AudioRead(&audio, buffer, READ_CHUNK);
        if (got > 0) {
            total_samples += (uint64_t) got;
            continue;
        }
        if (got == 0) {
            continue;
        }
        if (got == -1) {
            break;
        }
        read_failed = 1;
        read_errno = audio.read_errno;
        break;
    }

    AudioClose(&audio);

    if (read_failed && !g_stop_requested) {
        fprintf(stderr, "app: ошибка чтения raw-файла: %s\n",
                strerror(read_errno));
        return EXIT_FAILURE;
    }

    PrintSummary(total_samples, rate);
    return EXIT_SUCCESS;
}

static int RunCapture(const Options *options) {
    Audio audio;
    char error[256];
    int16_t buffer[READ_CHUNK];
    uint64_t total_samples = 0;
    int read_failed = 0;
    int source_eof = 0;
    int stopped;
    struct pollfd pfd;

    if (AudioCaptureOpen(&audio, options->device, options->rate, error,
                         sizeof error) != 0) {
        fprintf(stderr, "app: не удалось открыть источник звука: %s\n", error);
        return EXIT_FAILURE;
    }

    printf("Чтение с звуковой карты (arecord, %u Гц, моно, S16_LE).\n",
           options->rate);
    printf("Ctrl+C — остановить чтение.\n");
    (void) fflush(stdout);

    pfd.fd = audio.fd;
    pfd.events = POLLIN;
    pfd.revents = 0;

    while (!g_stop_requested) {
        long got;
        int poll_result;

        AudioDrainErrors(&audio);

        for (;;) {
            got = AudioRead(&audio, buffer, READ_CHUNK);
            if (got > 0) {
                total_samples += (uint64_t) got;
                continue;
            }
            if (got == 0) {
                break;
            }
            if (got == -1) {
                source_eof = 1;
                break;
            }
            read_failed = 1;
            source_eof = 1;
            break;
        }
        if (source_eof) {
            break;
        }

        pfd.revents = 0;
        poll_result = poll(&pfd, 1, 100);
        if (poll_result < 0) {
            if (errno == EINTR) {
                continue;
            }
            audio.read_errno = errno;
            read_failed = 1;
            break;
        }
    }

    stopped = g_stop_requested != 0;
    AudioDrainErrors(&audio);
    AudioClose(&audio);

    if (!stopped && (source_eof || read_failed)) {
        PrintCaptureError(&audio);
        return EXIT_FAILURE;
    }

    PrintSummary(total_samples, options->rate);
    return EXIT_SUCCESS;
}

int main(int argc, char **argv) {
    Options options;
    int parse_result;

    memset(&options, 0, sizeof options);
    options.device = "default";
    options.rate = 48000;

    parse_result = ParseOptions(argc, argv, &options);
    if (parse_result == 1) {
        return EXIT_SUCCESS;
    }
    if (parse_result < 0) {
        return 2;
    }

    if (InstallSignalHandlers() != 0) {
        fprintf(stderr, "app: не удалось установить обработчики сигналов: %s\n",
                strerror(errno));
        return EXIT_FAILURE;
    }

    if (options.raw_path != NULL) {
        return RunRaw(options.raw_path, options.rate);
    }
    return RunCapture(&options);
}
