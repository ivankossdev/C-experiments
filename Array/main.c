#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "array_handler.h"

/* ANSI-очистка экрана + курсор в 0,0 (Linux). */
#define ANSI_CLEAR "\033[2J\033[H"

/* Сколько полных циклов анимации показать перед выходом.
   Для отладки; в «финальной» версии заменить на бесконечный цикл. */
#define LOOP_COUNT 3

int main(void) {
    int state, step, count;

    state = 1;
    count = 0;

    while (1) {
        if (state == 1) {
            InitFrame(yR, xR);
            state = 2;
        } else if (state == 2) {
            Filling(yR, xR, '+', 0);
            state = 3;
        } else if (state == 3) {
            step = 1;
            do {
                Filling(yR, xR, ' ', step);
                step++;
                PrintObj();
                usleep(80000);
                fputs(ANSI_CLEAR, stdout);
                fflush(stdout);
                if (step >= yR - 1) state = 1;
            } while (state == 3);
            /* Финальный отладочный кадр: всё поле залито '-'. */
            Filling(yR, xR, '-', 0);
        }

        PrintObj();
        sleep(1);
        fputs(ANSI_CLEAR, stdout);
        fflush(stdout);

        count++;
        if (count > LOOP_COUNT) {
            break;
        }
    }
    return 0;
}