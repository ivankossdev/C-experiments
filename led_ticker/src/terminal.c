#include "terminal.h"

#include <signal.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static const char ClearScreen[] = "\033[2J\033[H";
static const char HideCursor[] = "\033[?25l";
static const char ShowCursor[] = "\033[?25h";
/* Восстановление терминала: показать курсор, очистить экран и вернуть его
   в начало. Одна запись — терминал не останется в промежуточном состоянии. */
static const char RestoreTerminal[] = "\033[?25h\033[2J\033[H";

static volatile sig_atomic_t cursor_hidden = 0;

static void WriteSequence(const char *sequence, size_t length){
    ssize_t result = write(STDOUT_FILENO, sequence, length);
    (void)result;
}

static void OnSignal(int signal_number){
    /* write() и _exit() безопасны в обработчике сигнала. */
    if(cursor_hidden){
        WriteSequence(RestoreTerminal, sizeof RestoreTerminal - 1);
    }
    _exit(128 + signal_number);
}

/* Ctrl+Z: сначала приводим терминал в порядок, затем останавливаемся.
   SIGSTOP перехватить нельзя, поэтому обработчик SIGTSTP остаётся на месте. */
static void OnStop(int signal_number){
    (void)signal_number;
    if(cursor_hidden){
        WriteSequence(RestoreTerminal, sizeof RestoreTerminal - 1);
    }
    kill(getpid(), SIGSTOP);
}

/* После fg/SIGCONT снова очищаем экран и прячем курсор: следующий кадр
   перерисует дисплей. */
static void OnContinue(int signal_number){
    (void)signal_number;
    if(!cursor_hidden) return;
    WriteSequence(ClearScreen, sizeof ClearScreen - 1);
    WriteSequence(HideCursor, sizeof HideCursor - 1);
}

bool TerminalInit(void){
    if(!isatty(STDOUT_FILENO)) return false;
    if(atexit(TerminalRestore) != 0) return false;

    struct sigaction action;
    memset(&action, 0, sizeof action);
    action.sa_handler = OnSignal;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;

    if(sigaction(SIGINT, &action, NULL) != 0) return false;
    if(sigaction(SIGTERM, &action, NULL) != 0) return false;
    if(sigaction(SIGHUP, &action, NULL) != 0) return false;
    if(sigaction(SIGQUIT, &action, NULL) != 0) return false;

    action.sa_handler = OnStop;
    if(sigaction(SIGTSTP, &action, NULL) != 0) return false;

    action.sa_handler = OnContinue;
    if(sigaction(SIGCONT, &action, NULL) != 0) return false;

    return true;
}

void TerminalClear(void){
    WriteSequence(ClearScreen, sizeof ClearScreen - 1);
}

void TerminalBegin(void){
    TerminalClear();
    /* Флаг выставляется до скрытия курсора: если сигнал придёт между
       записями, обработчик всё равно восстановит терминал. */
    cursor_hidden = 1;
    WriteSequence(HideCursor, sizeof HideCursor - 1);
}

void TerminalRestore(void){
    if(!cursor_hidden) return;
    WriteSequence(ShowCursor, sizeof ShowCursor - 1);
    cursor_hidden = 0;
}
