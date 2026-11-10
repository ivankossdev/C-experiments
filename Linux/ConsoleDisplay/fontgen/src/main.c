#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Геометрия глифа. Формат кадра в showtime — 5×7 (8-я строка паддинг 0x00). */
#define GLYPH_W 5
#define GLYPH_H 7
#define ARRAY_SIZE (GLYPH_H + 1) /* 7 строк + 0x00-паддинг */

static void print_usage(const char *prog) {
    fprintf(stderr, "Usage: %s <input.txt> <var_name>\n", prog);
    fprintf(stderr, "\n");
    fprintf(stderr, "  input.txt — %d строк по %d символов.\n", GLYPH_H, GLYPH_W);
    fprintf(stderr, "              '-' = пусто, '*' = пиксель.\n");
    fprintf(stderr, "  var_name  — имя переменной без префикса simvol_\n");
    fprintf(stderr, "              (например, A → simvol_A).\n");
    fprintf(stderr, "\n");
    fprintf(stderr, "Пример вывода:\n");
    fprintf(stderr, "  static const int simvol_A[8] = {0x0e, 0x11, 0x11, 0x1f, 0x11, 0x11, 0x11, 0x00};\n");
}

/*
 * Читает 7 строк по 5 символов из path, кодирует в out[0..6],
 * в out[7] кладёт 0x00 (паддинг). Возвращает 0 при успехе, -1 при ошибке
 * (сообщение — в stderr).
 */
static int read_glyph(const char *path, int out[ARRAY_SIZE]) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        fprintf(stderr, "error: cannot open '%s'\n", path);
        return -1;
    }

    char line[64];
    int row = 0;

    while (fgets(line, sizeof(line), fp)) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[--len] = '\0';
        }

        if (row >= GLYPH_H) {
            fprintf(stderr, "error: too many lines (expected exactly %d)\n", GLYPH_H);
            fclose(fp);
            return -1;
        }
        if (len != GLYPH_W) {
            fprintf(stderr, "error: line %d has %zu chars, expected %d\n", row + 1, len,
                    GLYPH_W);
            fclose(fp);
            return -1;
        }

        int val = 0;
        for (int gx = 0; gx < GLYPH_W; gx++) {
            switch (line[gx]) {
                case '-':
                    break;
                case '*':
                    val |= 1 << (GLYPH_W - 1 - gx); /* левый столбец = MSB */
                    break;
                default:
                    fprintf(stderr,
                            "error: line %d, col %d: unexpected '%c' (allowed: '-' '*')\n",
                            row + 1, gx + 1, line[gx]);
                    fclose(fp);
                    return -1;
            }
        }
        out[row++] = val;
    }

    fclose(fp);

    if (row != GLYPH_H) {
        fprintf(stderr, "error: got %d lines, expected %d\n", row, GLYPH_H);
        return -1;
    }

    out[GLYPH_H] = 0x00; /* паддинг */
    return 0;
}

/* Печатает готовую C-декларацию в stdout. */
static void print_c_decl(const char *var_name, const int data[ARRAY_SIZE]) {
    printf("static const int simvol_%s[%d] = {", var_name, ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("0x%02x", data[i]);
    }
    printf("};\n");
}

int main(int argc, char **argv) {
    if (argc == 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        print_usage(argv[0]);
        return 0;
    }
    if (argc != 3) {
        print_usage(argv[0]);
        return 1;
    }

    int data[ARRAY_SIZE];
    if (read_glyph(argv[1], data) != 0) {
        return 1;
    }

    print_c_decl(argv[2], data);
    return 0;
}