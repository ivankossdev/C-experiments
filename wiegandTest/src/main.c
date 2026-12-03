#include <stdio.h>
#include <stdlib.h>
#include "card_report.h"
#include "card_file.h"
#include "wiegand.h"

#define DEFAULT_CARDS_FILE "cards.txt"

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
        "  cards_file — path to text file with card codes (default: %s)\n"
        "Format: one code per line; '#' starts a comment.\n"
        "Accepts 6-hex (compact) or 24-hex (full) codes.\n",
        prog, DEFAULT_CARDS_FILE);
}

int main(int argc, char *argv[]) {
    if (argc > 2) {
        usage(argv[0]);
        return EXIT_USAGE;
    }
    const char *path = (argc == 2) ? argv[1] : DEFAULT_CARDS_FILE;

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

    int ok = 0, failed = 0;
    for (size_t i = 0; i < cards.count; i++) {
        printf("--- [line %d] %s ---\n",
               cards.items[i].line_no, cards.items[i].code);

        if (card_report_full(cards.items[i].code) != 0) {
            failed++;
            continue;
        }
        char compact[WIEGAND_COMPACT_HEX_LEN + 1];
        if (wiegand_full_to_compact(cards.items[i].code, compact) != WIEGAND_OK) {
            failed++;
            continue;
        }
        printf("Compact code:  %s\n\n", compact);
        ok++;
    }

    printf("=== Summary: %d OK, %d failed ===\n", ok, failed);
    card_list_free(&cards);
    return failed == 0 ? EXIT_OK : EXIT_REJECTED;
}