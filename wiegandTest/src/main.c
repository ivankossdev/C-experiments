#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "card_report.h"
#include "card_file.h"
#include "hex_codec.h"
#include "wiegand.h"

#define DEFAULT_CARDS_FILE "cards.txt"
#define INPUT_BUF          256

enum {
    EXIT_OK         = 0,
    EXIT_REJECTED   = 1,
    EXIT_USAGE      = 2,
    EXIT_IO         = 3,
    EXIT_OOM        = 4,
    EXIT_EMPTY      = 5
};

static void usage(const char *prog) {
    fprintf(stderr,
        "Usage: %s [cards_file]\n"
        "  no argument — interactive menu: enter a code manually or load a file\n"
        "  cards_file  — process the file non-interactively\n"
        "Format: one code per line; '#' starts a comment.\n"
        "Accepts 6-hex (compact) or 24-hex (full) codes.\n",
        prog);
}

/* Печатает отчёт по всем картам списка.
 * Возвращает число отвергнутых карт. */
static int process_cards(const CardList *cards) {
    int ok = 0, failed = 0;
    for (size_t i = 0; i < cards->count; i++) {
        printf("--- [line %d] %s ---\n",
               cards->items[i].line_no, cards->items[i].code);

        if (card_report_full(cards->items[i].code) != 0) {
            failed++;
            continue;
        }
        char compact[WIEGAND_COMPACT_HEX_LEN + 1];
        if (wiegand_full_to_compact(cards->items[i].code, compact) != WIEGAND_OK) {
            failed++;
            continue;
        }
        printf("Compact code:  %s\n\n", compact);
        ok++;
    }

    printf("=== Summary: %d OK, %d failed ===\n", ok, failed);
    return failed;
}

/* Читает строку с приглашением, обрезает \r\n и пробелы по краям.
 * Возвращает 0 при успехе, -1 при EOF. */
static int read_line(const char *prompt, char *buf, size_t size) {
    fputs(prompt, stdout);
    fflush(stdout);

    if (fgets(buf, (int)size, stdin) == NULL) return -1;

    /* Слишком длинная строка: остаток выбрасываем. */
    if (strchr(buf, '\n') == NULL) {
        int c;
        while ((c = getchar()) != EOF && c != '\n') { /* drain */ }
    }

    size_t n = strlen(buf);
    while (n > 0 && (buf[n - 1] == '\n' || buf[n - 1] == '\r' ||
                     buf[n - 1] == ' '  || buf[n - 1] == '\t')) {
        buf[--n] = '\0';
    }
    char *p = buf;
    while (*p == ' ' || *p == '\t') p++;
    if (p != buf) memmove(buf, p, strlen(p) + 1);
    return 0;
}

static const char *status_text(WiegandStatus st) {
    switch (st) {
        case WIEGAND_OK:              return "OK";
        case WIEGAND_ERR_INVALID_ARG: return "invalid argument";
        case WIEGAND_ERR_OOM:         return "out of memory";
        case WIEGAND_ERR_IO:          return "I/O error";
        default:                      return "load error";
    }
}

/* Ручной ввод: 6-hex (compact) или 24-hex (full).
 * Возвращает 0 — продолжить меню, -1 — EOF на stdin. */
static int menu_manual(void) {
    char input[INPUT_BUF];
    if (read_line("Enter code (6 hex compact or 24 hex full, "
                  "empty to cancel): ", input, sizeof(input)) != 0) {
        return -1;
    }
    if (input[0] == '\0') return 0;

    char full[WIEGAND_CARD_HEX_LEN + 1];
    size_t len = strlen(input);

    if (len == WIEGAND_COMPACT_HEX_LEN) {
        if (wiegand_compact_to_full(input, full) != WIEGAND_OK) {
            fprintf(stderr, "Invalid compact code \"%s\"\n", input);
            return 0;
        }
    } else if (len == WIEGAND_CARD_HEX_LEN) {
        uint8_t bytes[WIEGAND_CARD_BYTES];
        if (hex_to_bytes(input, WIEGAND_CARD_HEX_LEN, bytes) != 0) {
            fprintf(stderr, "Invalid full code \"%s\"\n", input);
            return 0;
        }
        char *norm = bytes_to_hex(bytes, WIEGAND_CARD_BYTES);
        if (norm == NULL) {
            fprintf(stderr, "Out of memory\n");
            return 0;
        }
        memcpy(full, norm, WIEGAND_CARD_HEX_LEN + 1);
        free(norm);
    } else {
        fprintf(stderr, "Unrecognized code length (%zu): expected %d or %d "
                        "hex chars\n",
                len, WIEGAND_COMPACT_HEX_LEN, WIEGAND_CARD_HEX_LEN);
        return 0;
    }

    printf("--- manual input ---\n");
    if (card_report_full(full) != 0) return 0;

    char compact[WIEGAND_COMPACT_HEX_LEN + 1];
    if (wiegand_full_to_compact(full, compact) == WIEGAND_OK) {
        printf("Compact code:  %s\n", compact);
    }
    return 0;
}

/* Загрузка из файла с путём, введённым в меню.
 * Возвращает 0 — продолжить меню, -1 — EOF на stdin. */
static int menu_file(void) {
    char path[INPUT_BUF];
    if (read_line("Cards file path [cards.txt]: ", path, sizeof(path)) != 0) {
        return -1;
    }
    if (path[0] == '\0') snprintf(path, sizeof(path), "%s", DEFAULT_CARDS_FILE);

    CardList cards;
    card_list_init(&cards);

    /* CARD_FILE_DEDUP — как в неинтерактивном режиме. */
    WiegandStatus st = card_file_load(path, CARD_FILE_DEDUP, &cards);
    if (st != WIEGAND_OK) {
        fprintf(stderr, "Failed to load \"%s\": %s\n", path, status_text(st));
        return 0;
    }
    if (cards.count == 0) {
        fprintf(stderr, "No cards loaded from \"%s\"\n", path);
        card_list_free(&cards);
        return 0;
    }

    printf("Loaded %zu card(s) from %s\n\n", cards.count, path);
    (void)process_cards(&cards);
    card_list_free(&cards);
    return 0;
}

static int run_interactive(void) {
    printf("Wiegand card converter\n");
    for (;;) {
        char choice[INPUT_BUF];
        printf("\n=== Menu ===\n"
               "1) Enter a card code manually\n"
               "2) Load cards from a file\n"
               "0) Exit\n");
        if (read_line("Choose [0-2]: ", choice, sizeof(choice)) != 0) {
            putchar('\n');
            return EXIT_OK;
        }
        if (choice[0] == '\0') continue;

        int rc;
        if (strcmp(choice, "0") == 0) {
            return EXIT_OK;
        } else if (strcmp(choice, "1") == 0) {
            rc = menu_manual();
        } else if (strcmp(choice, "2") == 0) {
            rc = menu_file();
        } else {
            fprintf(stderr, "Unknown choice \"%s\"\n", choice);
            continue;
        }

        if (rc != 0) {
            putchar('\n');
            return EXIT_OK;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc > 2) {
        usage(argv[0]);
        return EXIT_USAGE;
    }
    if (argc == 1) return run_interactive();

    const char *path = argv[1];

    CardList cards;
    card_list_init(&cards);

    /* CARD_FILE_DEDUP: эквивалентные full/compact представления одной
     * карты схлопываются в один отчёт. Битые по header/parity кадры
     * по-прежнему доходят до card_report_full (CARD_FILE_VALIDATE_PARITY
     * здесь не включён) и отвергаются с диагностикой. */
    WiegandStatus st = card_file_load(path, CARD_FILE_DEDUP, &cards);
    switch (st) {
        case WIEGAND_OK:              break;
        case WIEGAND_ERR_INVALID_ARG: return EXIT_USAGE;
        case WIEGAND_ERR_OOM:         return EXIT_OOM;
        case WIEGAND_ERR_IO:          return EXIT_IO;
        default:                      return EXIT_REJECTED;
    }
    if (cards.count == 0) {
        fprintf(stderr, "main: no cards loaded from \"%s\"\n", path);
        card_list_free(&cards);
        return EXIT_EMPTY;
    }

    printf("Loaded %zu card(s) from %s\n\n", cards.count, path);
    int failed = process_cards(&cards);
    card_list_free(&cards);
    return failed == 0 ? EXIT_OK : EXIT_REJECTED;
}
