#include <stdio.h>
#include <stdlib.h>
#include "card_report.h"
#include "card_file.h"
#include "wiegand.h"

#define DEFAULT_CARDS_FILE "cards.txt"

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
        return 2;
    }
    const char *path = (argc == 2) ? argv[1] : DEFAULT_CARDS_FILE;

    CardList cards;
    if (card_file_load(path, &cards) != 0) {
        fprintf(stderr, "main: failed to load \"%s\"\n", path);
        return 1;
    }
    if (cards.count == 0) {
        fprintf(stderr, "main: no cards loaded from \"%s\"\n", path);
        card_list_free(&cards);
        return 1;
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
        if (wiegand_full_to_compact(cards.items[i].code, compact) == 0) {
            printf("Compact code:  %s\n\n", compact);
        }
        ok++;
    }

    printf("=== Summary: %d OK, %d failed ===\n", ok, failed);
    card_list_free(&cards);
    return failed == 0 ? 0 : 1;
}