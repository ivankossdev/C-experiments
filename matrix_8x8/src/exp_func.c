#include <stdlib.h>
#include <unistd.h>
#include "display.h"
#include "exp_func.h"

static void RunShell(const char *command){
    int result = system(command);
    (void)result;
}

void TestRunString(const char *str){
    RunShell("clear");
    /* Скрываем курсор */
    RunShell("echo \033[?25l");

    ShiftLongString(str);

    /* Даём последнему кадру задержаться и очищаем терминал. */
    usleep(300000);
    ClearDisplay();
    RunShell("clear");

    /* Показываем курсор */
    RunShell("echo \033[?25h");
}
