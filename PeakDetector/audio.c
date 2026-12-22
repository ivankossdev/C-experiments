#include "audio.h"

#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

static void SleepMs(unsigned int milliseconds) {
    struct timespec remaining;

    remaining.tv_sec = (time_t) (milliseconds / 1000u);
    remaining.tv_nsec = (long) (milliseconds % 1000u) * 1000000L;
    while (nanosleep(&remaining, &remaining) == -1 && errno == EINTR) {
    }
}

static pid_t WaitPidRetry(pid_t pid, int *status, int options) {
    pid_t result;

    do {
        result = waitpid(pid, status, options);
    } while (result < 0 && errno == EINTR);
    return result;
}

static int SetNonBlocking(int fd) {
    int flags = fcntl(fd, F_GETFL);

    if (flags < 0) {
        return -1;
    }
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

static void AudioInitEmpty(Audio *audio) {
    memset(audio, 0, sizeof *audio);
    audio->fd = -1;
    audio->err_fd = -1;
    audio->pid = -1;
    audio->exit_code = -1;
}

static void SetError(char *err, size_t err_size, const char *text) {
    if (err == NULL || err_size == 0) {
        return;
    }
    (void) snprintf(err, err_size, "%s", text);
}

static void AppendChildError(Audio *audio, const char *data, size_t length) {
    size_t room;
    size_t copy;

    if (length == 0 || audio->child_error_len + 1 >= sizeof audio->child_error) {
        return;
    }
    room = sizeof audio->child_error - 1 - audio->child_error_len;
    copy = length < room ? length : room;
    memcpy(audio->child_error + audio->child_error_len, data, copy);
    audio->child_error_len += copy;
    audio->child_error[audio->child_error_len] = '\0';
}

void AudioDrainErrors(Audio *audio) {
    char buffer[256];

    if (audio == NULL || audio->err_fd < 0) {
        return;
    }

    for (;;) {
        ssize_t got = read(audio->err_fd, buffer, sizeof buffer);

        if (got > 0) {
            AppendChildError(audio, buffer, (size_t) got);
            continue;
        }
        if (got == 0) {
            close(audio->err_fd);
            audio->err_fd = -1;
            break;
        }
        if (errno == EINTR) {
            continue;
        }
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            break;
        }
        close(audio->err_fd);
        audio->err_fd = -1;
        break;
    }
}

static void StopChild(Audio *audio) {
    int status = 0;
    pid_t result;
    int attempt;

    if (audio->pid <= 0) {
        return;
    }

    result = WaitPidRetry(audio->pid, &status, WNOHANG);
    if (result == audio->pid) {
        audio->exit_code = WIFEXITED(status)
                               ? WEXITSTATUS(status)
                               : 128 + WTERMSIG(status);
        audio->pid = -1;
        return;
    }
    if (result < 0 && errno != EINTR) {
        audio->pid = -1;
        return;
    }

    (void) kill(audio->pid, SIGCONT);
    (void) kill(audio->pid, SIGTERM);
    for (attempt = 0; attempt < 20; attempt++) {
        result = WaitPidRetry(audio->pid, &status, WNOHANG);
        if (result == audio->pid) {
            audio->exit_code = WIFEXITED(status)
                                   ? WEXITSTATUS(status)
                                   : 128 + WTERMSIG(status);
            audio->pid = -1;
            return;
        }
        if (result < 0 && errno != EINTR) {
            audio->pid = -1;
            return;
        }
        SleepMs(10);
    }

    (void) kill(audio->pid, SIGKILL);
    result = WaitPidRetry(audio->pid, &status, 0);
    if (result == audio->pid) {
        audio->exit_code = WIFEXITED(status)
                               ? WEXITSTATUS(status)
                               : 128 + WTERMSIG(status);
    }
    audio->pid = -1;
}

static int StartChild(Audio *audio, const char *program, char *const argv[],
                      char *err, size_t err_size) {
    int out_pipe[2] = {-1, -1};
    int err_pipe[2] = {-1, -1};
    pid_t pid;

    if (pipe(out_pipe) != 0) {
        SetError(err, err_size, strerror(errno));
        return -1;
    }
    if (pipe(err_pipe) != 0) {
        int saved = errno;

        close(out_pipe[0]);
        close(out_pipe[1]);
        SetError(err, err_size, strerror(saved));
        return -1;
    }

    pid = fork();
    if (pid < 0) {
        int saved = errno;

        close(out_pipe[0]);
        close(out_pipe[1]);
        close(err_pipe[0]);
        close(err_pipe[1]);
        SetError(err, err_size, strerror(saved));
        return -1;
    }

    if (pid == 0) {
        close(out_pipe[0]);
        close(err_pipe[0]);
        if (dup2(out_pipe[1], STDOUT_FILENO) < 0 ||
            dup2(err_pipe[1], STDERR_FILENO) < 0) {
            _exit(126);
        }
        close(out_pipe[1]);
        close(err_pipe[1]);

        execvp(program, argv);
        dprintf(STDERR_FILENO, "не удалось запустить %s: %s\n", program,
                strerror(errno));
        _exit(127);
    }

    close(out_pipe[1]);
    close(err_pipe[1]);
    audio->fd = out_pipe[0];
    audio->err_fd = err_pipe[0];
    audio->pid = pid;

    if (SetNonBlocking(audio->fd) != 0 ||
        SetNonBlocking(audio->err_fd) != 0) {
        int saved = errno;

        AudioClose(audio);
        SetError(err, err_size, strerror(saved));
        return -1;
    }

    return 0;
}

int AudioCaptureOpen(Audio *audio, const char *device, unsigned int rate,
                     char *err, size_t err_size) {
    char rate_text[32];
    char *argv[16];

    if (audio == NULL || device == NULL || device[0] == '\0') {
        SetError(err, err_size, "не задано устройство захвата");
        return -1;
    }
    if (rate < AUDIO_RATE_MIN || rate > AUDIO_RATE_MAX) {
        SetError(err, err_size, "частота вне поддерживаемого диапазона");
        return -1;
    }

    AudioInitEmpty(audio);
    (void) snprintf(rate_text, sizeof rate_text, "%u", rate);

    argv[0] = "arecord";
    argv[1] = "-q";
    argv[2] = "--file-type";
    argv[3] = "raw";
    argv[4] = "--format";
    argv[5] = "S16_LE";
    argv[6] = "--rate";
    argv[7] = rate_text;
    argv[8] = "--channels";
    argv[9] = "1";
    argv[10] = "--device";
    argv[11] = (char *) device;
    argv[12] = NULL;

    if (StartChild(audio, "arecord", argv, err, err_size) != 0) {
        return -1;
    }
    audio->source = AUDIO_SOURCE_CAPTURE;
    audio->rate = rate;
    return 0;
}

/*
 * В PipeWire 1.0.x у pw-record ещё нет ключа -a/--raw, и stdout уже содержит
 * сырые сэмплы. В новых версиях без -a libsndfile оборачивает поток в AU,
 * поэтому ключ передаём только той версии, которая его понимает.
 */
static int PwRecordSupportsRaw(void) {
    pid_t pid;
    pid_t waited;
    int status = 0;

    pid = fork();
    if (pid < 0) {
        return 0;
    }
    if (pid == 0) {
        int devnull = open("/dev/null", O_WRONLY);

        if (devnull < 0 ||
            dup2(devnull, STDOUT_FILENO) < 0 ||
            dup2(devnull, STDERR_FILENO) < 0) {
            _exit(127);
        }
        if (devnull > STDERR_FILENO) {
            close(devnull);
        }
        execlp("pw-record", "pw-record", "-a", "-h", (char *) NULL);
        _exit(127);
    }
    waited = WaitPidRetry(pid, &status, 0);
    return waited == pid && WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

int AudioMonitorOpen(Audio *audio, const char *target, unsigned int rate,
                     char *err, size_t err_size) {
    char rate_text[32];
    char *argv[16];
    size_t argument = 0;

    if (audio == NULL || target == NULL || target[0] == '\0') {
        SetError(err, err_size, "не задан монитор PipeWire");
        return -1;
    }
    if (rate < AUDIO_RATE_MIN || rate > AUDIO_RATE_MAX) {
        SetError(err, err_size, "частота вне поддерживаемого диапазона");
        return -1;
    }

    AudioInitEmpty(audio);
    (void) snprintf(rate_text, sizeof rate_text, "%u", rate);

    argv[argument++] = "pw-record";
    if (PwRecordSupportsRaw()) {
        argv[argument++] = "-a";
    }
    argv[argument++] = "-P";
    argv[argument++] = (char *) AUDIO_PIPEWIRE_MONITOR_PROPERTY;
    argv[argument++] = "--target";
    argv[argument++] = (char *) target;
    argv[argument++] = "--rate";
    argv[argument++] = rate_text;
    argv[argument++] = "--channels";
    argv[argument++] = "1";
    argv[argument++] = "--format";
    argv[argument++] = "s16";
    argv[argument++] = "-";
    argv[argument] = NULL;

    if (StartChild(audio, "pw-record", argv, err, err_size) != 0) {
        return -1;
    }
    audio->source = AUDIO_SOURCE_CAPTURE;
    audio->rate = rate;
    return 0;
}

int AudioFileOpen(Audio *audio, const char *path, unsigned int rate,
                  char *err, size_t err_size) {
    struct stat st;
    int fd;

    if (audio == NULL || path == NULL || path[0] == '\0') {
        SetError(err, err_size, "не задан raw-файл");
        return -1;
    }
    if (rate < AUDIO_RATE_MIN || rate > AUDIO_RATE_MAX) {
        SetError(err, err_size, "частота вне поддерживаемого диапазона");
        return -1;
    }

    AudioInitEmpty(audio);
    fd = open(path, O_RDONLY);
    if (fd < 0) {
        SetError(err, err_size, strerror(errno));
        return -1;
    }
    if (fstat(fd, &st) != 0) {
        int saved = errno;

        close(fd);
        SetError(err, err_size, strerror(saved));
        return -1;
    }
    if (!S_ISREG(st.st_mode)) {
        close(fd);
        SetError(err, err_size, "raw-источник должен быть обычным файлом");
        return -1;
    }
    if (st.st_size == 0) {
        close(fd);
        SetError(err, err_size, "raw-файл пуст");
        return -1;
    }

    audio->source = AUDIO_SOURCE_FILE;
    audio->fd = fd;
    audio->rate = rate;
    audio->exit_code = 0;
    return 0;
}

long AudioRead(Audio *audio, int16_t *samples, size_t max_samples) {
    unsigned char raw[2048];
    size_t carry;
    size_t want;
    size_t total;
    size_t i;
    size_t produced = 0;
    ssize_t got;

    if (audio == NULL || audio->fd < 0 || samples == NULL ||
        max_samples == 0) {
        return 0;
    }
    if (audio->eof) {
        return -1;
    }

    carry = audio->tail_len;
    want = max_samples * 2;
    if (want > sizeof raw) {
        want = sizeof raw;
    }
    if (want <= carry) {
        return 0;
    }
    if (carry != 0) {
        raw[0] = audio->tail[0];
    }

    do {
        got = read(audio->fd, raw + carry, want - carry);
    } while (got < 0 && errno == EINTR);

    if (got < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            return 0;
        }
        audio->read_errno = errno;
        audio->eof = 1;
        audio->tail_len = 0;
        return -2;
    }
    if (got == 0) {
        audio->eof = 1;
        audio->tail_len = 0;
        return -1;
    }

    total = carry + (size_t) got;
    for (i = 0; i + 1 < total; i += 2) {
        uint16_t raw_sample = (uint16_t) raw[i] |
                              (uint16_t) ((uint16_t) raw[i + 1] << 8);
        int32_t value = raw_sample <= 0x7fffu
                            ? (int32_t) raw_sample
                            : (int32_t) raw_sample - 0x10000;

        samples[produced++] = (int16_t) value;
    }
    audio->tail_len = total - i;
    if (audio->tail_len != 0) {
        audio->tail[0] = raw[i];
    }
    return (long) produced;
}

void AudioClose(Audio *audio) {
    if (audio == NULL) {
        return;
    }

    AudioDrainErrors(audio);
    StopChild(audio);
    AudioDrainErrors(audio);

    if (audio->fd >= 0) {
        close(audio->fd);
        audio->fd = -1;
    }
    if (audio->err_fd >= 0) {
        close(audio->err_fd);
        audio->err_fd = -1;
    }
    audio->tail_len = 0;
}
