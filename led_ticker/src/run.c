#include "display.h"
#include "run.h"
#include "terminal.h"

void RunString(const char *str, unsigned int delay_ms){
    TerminalBegin();
    ShiftLongString(str, delay_ms);
    ClearDisplay();
    TerminalClear();
    TerminalRestore();
}
