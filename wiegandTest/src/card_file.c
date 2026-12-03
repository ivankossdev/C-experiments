#include "card_file.h"
#include "hex_codec.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_BUF 128

static int extract_token(const char *line, char *buf, size_t bufsz) {
    const char *p = line;
    while (*p == ' ' || *p == '\t') p++;
    if (*p == '\0' || *p == '\n' || *p == '\r' || *p == '#') return 0;

    size_t n = 0;
    while (p[n] && p[n] != '\n' && p[n] != '\r'
           && p[n] != ' ' && p[n] != '\t' && p[n] != '#') {
        n++;
    }
    if (n == 0) return 0;
    if (n >= bufsz) return -1;

    const char *rest = p + n;
    while (*rest == ' ' || *rest == '\t') rest++;
    if (*rest != '\0' && *rest != '\n' && *rest != '\r' && *rest != '#') {
        return -2;
    }

    memcpy(buf, p, n);
    buf[n] = '\0';
    return 1;
}

static int is_comment_or_blank(const char *line) {
    const char *p = line;
    while (*p == ' ' || *p == '\t') p++;
    return (*p == '#' || *p == '\0' || *p == '\n' || *p == '\r');
}

static void drain_line(FILE *stream) {
    int c;
    while ((c = fgetc(stream)) != EOF && c != '\n') { /* drain */ }
}

/* Возвращает 1, если code уже есть в list (сравнение по нормализованному
 * full-коду), 0 — иначе. O(n); для сотен карт этого достаточно. */
static int card_list_contains(const CardList *list, const char *code) {
    for (size_t i = 0; i < list->count; i++) {
        if (memcmp(list->items[i].code, code, WIEGAND_CARD_HEX_LEN + 1) == 0) {
            return 1;
        }
    }
    return 0;
}

static int append_entry(CardList *list, const char *full_code, int line_no) {
    if (list->count == list->capacity) {
        size_t cap = list->capacity ? list->capacity * 2 : 8;
        CardEntry *items = realloc(list->items, cap * sizeof(CardEntry));
        if (items == NULL) return -1;
        list->items = items;
        list->capacity = cap;
    }
    memcpy(list->items[list->count].code, full_code, WIEGAND_CARD_HEX_LEN + 1);
    list->items[list->count].line_no = line_no;
    list->count++;
    return 0;
}

void card_list_init(CardList *list) {
    if (list == NULL) return;
    list->items    = NULL;
    list->count    = 0;
    list->capacity = 0;
}

void card_list_free(CardList *list) {
    if (list == NULL) return;
    free(list->items);
    card_list_init(list);
}

WiegandStatus card_file_load_stream(FILE *stream, const char *name,
                                    CardFileFlags flags, CardList *out) {
    if (stream == NULL || out == NULL) return WIEGAND_ERR_INVALID_ARG;

    /* «load» = replace: освобождаем предыдущее содержимое (если было). */
    card_list_free(out);

    const char *label = (name != NULL) ? name : "<stream>";

    char line[LINE_BUF];
    int  line_no = 0;

    while (fgets(line, sizeof(line), stream) != NULL) {
        line_no++;

        size_t got = strlen(line);
        int overflow = (got == sizeof(line) - 1 && line[got - 1] != '\n');

        if (overflow) {
            int comment_or_blank = is_comment_or_blank(line);
            drain_line(stream);
            if (!comment_or_blank) {
                fprintf(stderr, "%s:%d: line too long, skipped\n",
                        label, line_no);
            }
            continue;
        }

        char token[WIEGAND_CARD_HEX_LEN + 1];
        int r = extract_token(line, token, sizeof(token));
        if (r == 0) continue;
        if (r == -1) {
            fprintf(stderr, "%s:%d: code too long, skipped\n", label, line_no);
            continue;
        }
        if (r == -2) {
            fprintf(stderr, "%s:%d: unexpected trailing content, skipped\n",
                    label, line_no);
            continue;
        }

        size_t len = strlen(token);
        char   full[WIEGAND_CARD_HEX_LEN + 1];

        if (len == WIEGAND_COMPACT_HEX_LEN) {
            if (wiegand_compact_to_full(token, full) != WIEGAND_OK) {
                fprintf(stderr, "%s:%d: invalid compact code \"%s\", skipped\n",
                        label, line_no, token);
                continue;
            }
        } else if (len == WIEGAND_CARD_HEX_LEN) {
            uint8_t tmp[WIEGAND_CARD_BYTES];
            if (hex_to_bytes(token, WIEGAND_CARD_HEX_LEN, tmp) != 0) {
                fprintf(stderr, "%s:%d: invalid full code \"%s\", skipped\n",
                        label, line_no, token);
                continue;
            }
            char *norm = bytes_to_hex(tmp, WIEGAND_CARD_BYTES);
            if (norm == NULL) goto oom;
            memcpy(full, norm, WIEGAND_CARD_HEX_LEN + 1);
            free(norm);
        } else {
            fprintf(stderr, "%s:%d: unrecognized code length (%zu), "
                            "expected %d or %d, skipped\n",
                    label, line_no, len,
                    WIEGAND_COMPACT_HEX_LEN, WIEGAND_CARD_HEX_LEN);
            continue;
        }

        /* Строгий режим: header + parity. */
        if (flags & CARD_FILE_VALIDATE_PARITY) {
            uint8_t check[WIEGAND_CARD_BYTES];
            WiegandStatus st = WIEGAND_ERR_INVALID_HEX;
            if (hex_to_bytes(full, WIEGAND_CARD_HEX_LEN, check) == 0) {
                st = wiegand_validate_frame(check);
            }
            if (st != WIEGAND_OK) {
                fprintf(stderr,
                        "%s:%d: invalid header/parity (%d), skipped (strict mode)\n",
                        label, line_no, (int)st);
                continue;
            }
        }

        /* Дедупликация: тот же full-код уже в списке — skip. */
        if ((flags & CARD_FILE_DEDUP) && card_list_contains(out, full)) {
            fprintf(stderr, "%s:%d: duplicate, skipped (dedup)\n",
                    label, line_no);
            continue;
        }

        if (append_entry(out, full, line_no) != 0) goto oom;
    }

    if (ferror(stream)) {
        fprintf(stderr, "%s: read error\n", label);
        card_list_free(out);
        return WIEGAND_ERR_IO;
    }
    return WIEGAND_OK;

oom:
    fprintf(stderr, "%s: out of memory\n", label);
    card_list_free(out);
    return WIEGAND_ERR_OOM;
}

WiegandStatus card_file_load(const char *path, CardFileFlags flags, CardList *out) {
    if (path == NULL || out == NULL) return WIEGAND_ERR_INVALID_ARG;

    FILE *f = fopen(path, "r");
    if (f == NULL) {
        fprintf(stderr, "card_file_load: cannot open \"%s\"\n", path);
        /* «load» = «replace» и при ошибке открытия: старое содержимое
         * освобождаем, а не теряем указатель (иначе — утечка). */
        card_list_free(out);
        return WIEGAND_ERR_IO;
    }
    WiegandStatus st = card_file_load_stream(f, path, flags, out);
    fclose(f);
    return st;
}