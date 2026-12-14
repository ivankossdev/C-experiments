#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "run.h"
#include "terminal.h"

static void PrintUsage(FILE *stream, const char *program){
    fprintf(stream,
            "Использование: %s [текст] [задержка_мс]\n"
            "  текст        по умолчанию \"Hello led!\"\n"
            "  задержка_мс  целое число от 1 до 5000, по умолчанию 50\n",
            program);
}

int main(int argc, char **argv){
    const char *text = "Hello led!";
    unsigned int delay_ms = 50;

    if(argc > 1 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)){
        PrintUsage(stdout, argv[0]);
        return 0;
    }
    if(argc > 1) text = argv[1];
    if(argc > 2){
        char *end = NULL;
        errno = 0;
        long value = strtol(argv[2], &end, 10);
        if(end == argv[2] || *end != '\0' || errno != 0 || value < 1 || value > 5000){
            PrintUsage(stderr, argv[0]);
            return 2;
        }
        delay_ms = (unsigned int)value;
    }
    if(argc > 3){
        PrintUsage(stderr, argv[0]);
        return 2;
    }

    if(!TerminalInit()){
        fprintf(stderr, "Ошибка: не удалось инициализировать терминал "
                        "(stdout должен быть TTY).\n");
        return 1;
    }

    RunString(text, delay_ms);
    return 0;
}
