#include "sources.h"

#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define CARD_MAX 64
#define CARD_NAME_MAX 96
#define PCM_NAME_MAX 96
#define LINE_BUFFER_MAX 512

typedef struct {
    unsigned int number;
    char name[CARD_NAME_MAX];
} CardInfo;

static void SetError(char *err, size_t err_size, const char *text) {
    if (err != NULL && err_size > 0) {
        (void) snprintf(err, err_size, "%s", text);
    }
}

static const char *NextLine(const char **cursor, char *line, size_t line_size) {
    const char *start = *cursor;
    const char *newline;
    size_t length;
    size_t copy;

    if (start == NULL || *start == '\0' || line_size == 0) {
        return NULL;
    }

    newline = strchr(start, '\n');
    length = newline != NULL ? (size_t) (newline - start) : strlen(start);
    copy = length < line_size - 1 ? length : line_size - 1;
    memcpy(line, start, copy);
    line[copy] = '\0';

    *cursor = newline != NULL ? newline + 1 : start + length;
    return line;
}

static int ParseCardLine(const char *line, CardInfo *card) {
    const char *p = line;
    const char *close_bracket;
    const char *description;
    const char *separator;
    char *end = NULL;
    unsigned long number;
    size_t length;

    while (*p == ' ' || *p == '\t') {
        p++;
    }
    if (*p < '0' || *p > '9') {
        return 0;
    }
    number = strtoul(p, &end, 10);
    if (end == p || number > 1000000ul) {
        return 0;
    }

    p = end;
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    if (*p != '[') {
        return 0;
    }
    close_bracket = strchr(p, ']');
    if (close_bracket == NULL || close_bracket[1] != ':') {
        return 0;
    }

    p = close_bracket + 2;
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    separator = strstr(p, " - ");
    description = separator != NULL ? separator + 3 : p;
    length = strcspn(description, "\r\n");
    if (length >= sizeof card->name) {
        length = sizeof card->name - 1;
    }
    memcpy(card->name, description, length);
    card->name[length] = '\0';
    while (length > 0 &&
           (card->name[length - 1] == ' ' || card->name[length - 1] == '\t')) {
        card->name[--length] = '\0';
    }
    if (length == 0) {
        return 0;
    }

    card->number = (unsigned int) number;
    return 1;
}

static const char *FindCard(const CardInfo *cards, size_t count,
                            unsigned int number) {
    size_t i;

    for (i = 0; i < count; i++) {
        if (cards[i].number == number) {
            return cards[i].name;
        }
    }
    return NULL;
}

static void MakeShortName(const char *text, char *out, size_t out_size) {
    const unsigned char *p = (const unsigned char *) text;
    size_t i = 0;

    if (out_size == 0) {
        return;
    }
    while (*p != '\0' && i + 1 < out_size) {
        unsigned char ch = *p++;

        if (ch < 0x20 || ch > 0x7e) {
            ch = '?';
        }
        out[i++] = (char) ch;
    }
    while (i > 0 && out[i - 1] == ' ') {
        i--;
    }
    out[i] = '\0';
}

static int IsCaptureField(const char *start, const char *end) {
    size_t length = (size_t) (end - start);

    if (length < 7 || strncmp(start, "capture", 7) != 0) {
        return 0;
    }
    return length == 7 || start[7] == ' ' || start[7] == '\t' ||
           (start[7] >= '0' && start[7] <= '9');
}

static int ParsePcmLine(const char *line, const CardInfo *cards,
                        size_t card_count, Source *source) {
    const char *p = line;
    const char *rest;
    const char *card_name;
    char *end = NULL;
    unsigned long card;
    unsigned long device;
    char pcm_name[PCM_NAME_MAX];
    int capture = 0;
    int field_index = 0;

    while (*p == ' ' || *p == '\t') {
        p++;
    }
    if (*p < '0' || *p > '9') {
        return 0;
    }
    card = strtoul(p, &end, 10);
    if (end == p || *end != '-') {
        return 0;
    }
    p = end + 1;
    if (*p < '0' || *p > '9') {
        return 0;
    }
    device = strtoul(p, &end, 10);
    if (end == p || *end != ':' || card > 1000000ul || device > 1000000ul) {
        return 0;
    }
    p = end + 1;
    rest = p;
    pcm_name[0] = '\0';

    while (rest != NULL) {
        const char *colon = strchr(rest, ':');
        const char *start = rest;
        const char *stop = colon != NULL ? colon : rest + strlen(rest);

        while (start < stop && (*start == ' ' || *start == '\t')) {
            start++;
        }
        while (stop > start &&
               (stop[-1] == ' ' || stop[-1] == '\t' || stop[-1] == '\r')) {
            stop--;
        }

        if (field_index == 0) {
            size_t length = (size_t) (stop - start);

            if (length >= sizeof pcm_name) {
                length = sizeof pcm_name - 1;
            }
            memcpy(pcm_name, start, length);
            pcm_name[length] = '\0';
        } else if (IsCaptureField(start, stop)) {
            capture = 1;
        }
        field_index++;
        rest = colon != NULL ? colon + 1 : NULL;
    }

    if (!capture || pcm_name[0] == '\0') {
        return 0;
    }

    memset(source, 0, sizeof *source);
    source->card = (unsigned int) card;
    source->device = (unsigned int) device;
    (void) snprintf(source->id, sizeof source->id, "plughw:%lu,%lu",
                    card, device);

    card_name = FindCard(cards, card_count, (unsigned int) card);
    if (card_name != NULL) {
        (void) snprintf(source->name, sizeof source->name, "%s - %s",
                        card_name, pcm_name);
    } else {
        (void) snprintf(source->name, sizeof source->name, "card %lu - %s",
                        card, pcm_name);
    }
    MakeShortName(pcm_name, source->short_name, sizeof source->short_name);
    return 1;
}

static void SortSources(SourceList *list) {
    size_t i;

    for (i = 1; i < list->count; i++) {
        Source key = list->items[i];
        size_t j = i;

        while (j > 0 &&
               (list->items[j - 1].card > key.card ||
                (list->items[j - 1].card == key.card &&
                 list->items[j - 1].device > key.device))) {
            list->items[j] = list->items[j - 1];
            j--;
        }
        list->items[j] = key;
    }
}

static bool PcmDeviceBusy(unsigned int card, unsigned int device) {
    char directory[512];
    DIR *dir;
    struct dirent *entry;
    bool found = false;
    bool has_free = false;

    (void) snprintf(directory, sizeof directory, "/proc/asound/card%u/pcm%uc",
                    card, device);
    dir = opendir(directory);
    if (dir == NULL) {
        return false;
    }

    while ((entry = readdir(dir)) != NULL) {
        char status_path[1024];
        FILE *status;
        char line[128];

        if (strncmp(entry->d_name, "sub", 3) != 0) {
            continue;
        }
        (void) snprintf(status_path, sizeof status_path, "%s/%s/status",
                        directory, entry->d_name);
        status = fopen(status_path, "r");
        if (status == NULL) {
            continue;
        }
        if (fgets(line, sizeof line, status) != NULL) {
            found = true;
            if (strstr(line, "closed") != NULL) {
                has_free = true;
            }
        }
        fclose(status);
        if (has_free) {
            break;
        }
    }
    closedir(dir);
    return found && !has_free;
}

int SourcesParse(const char *cards_text, const char *pcm_text,
                 SourceList *list, char *err, size_t err_size) {
    const char *cursor;
    char line[LINE_BUFFER_MAX];
    CardInfo cards[CARD_MAX];
    size_t card_count = 0;

    if (cards_text == NULL || pcm_text == NULL || list == NULL) {
        SetError(err, err_size, "не переданы данные списка источников");
        return -1;
    }

    list->count = 0;
    cursor = cards_text;
    while (card_count < CARD_MAX &&
           NextLine(&cursor, line, sizeof line) != NULL) {
        if (ParseCardLine(line, &cards[card_count])) {
            card_count++;
        }
    }

    cursor = pcm_text;
    while (list->count < SOURCES_MAX &&
           NextLine(&cursor, line, sizeof line) != NULL) {
        Source source;

        if (ParsePcmLine(line, cards, card_count, &source)) {
            list->items[list->count++] = source;
        }
    }

    SortSources(list);
    return 0;
}

static char *ReadFileText(const char *path, char *err, size_t err_size) {
    FILE *file = fopen(path, "r");
    char *data = NULL;
    size_t length = 0;
    size_t capacity = 0;

    if (file == NULL) {
        char message[256];

        (void) snprintf(message, sizeof message, "не удалось открыть %s: %s",
                        path, strerror(errno));
        SetError(err, err_size, message);
        return NULL;
    }

    for (;;) {
        size_t available;
        size_t got;

        if (length + 1 >= capacity) {
            size_t new_capacity = capacity == 0 ? 4096 : capacity * 2;
            char *tmp = realloc(data, new_capacity);

            if (tmp == NULL) {
                SetError(err, err_size, "не хватает памяти для чтения файла");
                free(data);
                fclose(file);
                return NULL;
            }
            data = tmp;
            capacity = new_capacity;
        }

        available = capacity - length - 1;
        got = fread(data + length, 1, available, file);
        length += got;
        if (got < available) {
            if (ferror(file)) {
                char message[256];

                (void) snprintf(message, sizeof message,
                                "не удалось прочитать %s: %s", path,
                                strerror(errno));
                SetError(err, err_size, message);
                free(data);
                fclose(file);
                return NULL;
            }
            break;
        }
    }

    fclose(file);
    data[length] = '\0';
    return data;
}

int SourcesLoad(SourceList *list, char *err, size_t err_size) {
    char *cards_text;
    char *pcm_text;
    int result;
    size_t i;

    if (list == NULL) {
        SetError(err, err_size, "не передан список источников");
        return -1;
    }

    cards_text = ReadFileText("/proc/asound/cards", err, err_size);
    if (cards_text == NULL) {
        return -1;
    }
    pcm_text = ReadFileText("/proc/asound/pcm", err, err_size);
    if (pcm_text == NULL) {
        free(cards_text);
        return -1;
    }

    result = SourcesParse(cards_text, pcm_text, list, err, err_size);
    free(cards_text);
    free(pcm_text);
    if (result != 0) {
        return result;
    }

    for (i = 0; i < list->count; i++) {
        list->items[i].busy = PcmDeviceBusy(list->items[i].card,
                                            list->items[i].device);
    }
    return 0;
}

void SourcesPrint(FILE *out, const SourceList *list) {
    size_t i;

    if (out == NULL) {
        return;
    }

    fprintf(out, "Источники звука:\n");
    fprintf(out, "  %2d  %-16s %s\n", 0, "default",
            "источник захвата по умолчанию (обычно микрофон)");
    fprintf(out, "  %2s  %-16s %s\n", "s", "system",
            "системный звук — то, что играет (PipeWire monitor)");

    if (list == NULL) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        fprintf(out, "  %2zu  %-16s %s%s\n", i + 1, list->items[i].id,
                list->items[i].name, list->items[i].busy ? " [занято]" : "");
    }
}

SourceSelectResult SourcesSelect(const SourceList *list, unsigned int index,
                                 const char **device_id, const char **label,
                                 char *err, size_t err_size) {
    const Source *source;
    char message[SOURCE_NAME_MAX + 64];

    if (device_id != NULL) {
        *device_id = NULL;
    }
    if (label != NULL) {
        *label = NULL;
    }

    if (index == 0) {
        if (device_id != NULL) {
            *device_id = SOURCE_DEFAULT_ID;
        }
        if (label != NULL) {
            *label = SOURCE_DEFAULT_ID;
        }
        return SOURCE_SELECT_OK;
    }

    if (list == NULL || index > list->count) {
        (void) snprintf(message, sizeof message,
                        "нет источника с номером %u (доступно 0..%zu)", index,
                        list != NULL ? list->count : (size_t) 0);
        SetError(err, err_size, message);
        return SOURCE_SELECT_INVALID;
    }

    source = &list->items[index - 1];
    if (source->busy) {
        (void) snprintf(message, sizeof message, "источник %u (%s) занят",
                        index, source->name);
        SetError(err, err_size, message);
        return SOURCE_SELECT_BUSY;
    }

    if (device_id != NULL) {
        *device_id = source->id;
    }
    if (label != NULL) {
        *label = source->short_name;
    }
    return SOURCE_SELECT_OK;
}

static char *TrimLine(char *line) {
    char *end;

    while (*line == ' ' || *line == '\t') {
        line++;
    }
    end = line + strlen(line);
    while (end > line &&
           (end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\r' ||
            end[-1] == '\n')) {
        end--;
    }
    *end = '\0';
    return line;
}

int SourcesChoose(const SourceList *list, FILE *in, FILE *out,
                  unsigned int *index, char *err, size_t err_size) {
    char line[128];

    if (in == NULL || out == NULL || index == NULL) {
        SetError(err, err_size, "не переданы потоки для выбора источника");
        return -1;
    }

    SourcesPrint(out, list);
    for (;;) {
        char *text;
        char *end = NULL;
        unsigned long value;
        SourceSelectResult selected;
        bool too_long = false;

        fprintf(out, "Выберите источник [0/s]: ");
        (void) fflush(out);

        if (fgets(line, sizeof line, in) == NULL) {
            if (ferror(in)) {
                SetError(err, err_size, "ошибка чтения выбора источника");
                return -1;
            }
            *index = 0;
            return 0;
        }

        if (strchr(line, '\n') == NULL && !feof(in)) {
            int ch;

            too_long = true;
            while ((ch = fgetc(in)) != '\n' && ch != EOF) {
            }
        }

        text = TrimLine(line);
        if (too_long) {
            fprintf(out, "Неверный номер источника.\n");
            continue;
        }
        if (*text == '\0') {
            *index = 0;
            return 0;
        }
        if (strcasecmp(text, "s") == 0 || strcasecmp(text, "system") == 0) {
            *index = SOURCE_SYSTEM_INDEX;
            return 0;
        }
        if (*text < '0' || *text > '9') {
            fprintf(out, "Неверный номер источника.\n");
            continue;
        }

        errno = 0;
        value = strtoul(text, &end, 10);
        if (end == text || *end != '\0' || errno != 0 ||
            value > SOURCES_MAX) {
            fprintf(out, "Неверный номер источника.\n");
            continue;
        }

        selected = SourcesSelect(list, (unsigned int) value, NULL, NULL, err,
                                 err_size);
        if (selected == SOURCE_SELECT_OK) {
            *index = (unsigned int) value;
            return 0;
        }
        fprintf(out, "%s\n",
                err != NULL && err[0] != '\0'
                    ? err
                    : "Неверный номер источника.");
    }
}
