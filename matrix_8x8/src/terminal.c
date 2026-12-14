#include "terminal.h"

#include <signal.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static const char ClearScreen[] = "\033[2J\033[H";
static const char HideCursor[] = "\033[?25l";
static const char ShowCursor[] = "\033[?25h";

static bool cursor_hidden = false;

static void WriteSequence(const char *sequence, size_t length){
    ssize_t result = write(STDOUT_FILENO, sequence, length);
    (void)result;
}

static void OnSignal(int signal_number){
    /* write() и _exit() безопасны в обработчике сигнала. */
    WriteSequence(ShowCursor, sizeof ShowCursor - 1);
    _exit(128 + signal_number);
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

    return true;
}

void TerminalClear(void){
    WriteSequence(ClearScreen, sizeof ClearScreen - 1);
}

void TerminalBegin(void){
    TerminalClear();
    WriteSequence(HideCursor, sizeof HideCursor - 1);
    cursor_hidden = true;
}

void TerminalRestore(void){
    if(!cursor_hidden) return;
    WriteSequence(ShowCursor, sizeof ShowCursor - 1);
    cursor_hidden = false;
}
