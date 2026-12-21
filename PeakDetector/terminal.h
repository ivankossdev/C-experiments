#ifndef TERMINAL_H
#define TERMINAL_H

#include <signal.h>

/* Флаги, которые выставляют обработчики сигналов. */
extern volatile sig_atomic_t g_stop_requested;
extern volatile sig_atomic_t g_resize_requested;
extern volatile sig_atomic_t g_suspend_requested;

/* Устанавливает обработчики SIGINT/SIGTERM/SIGHUP/SIGQUIT/SIGWINCH/SIGTSTP. */
int TerminalInstallSignals(void);

/* Альтернативный экран, скрытый курсор, очистка. */
void TerminalEnter(void);

/* Показать курсор и вернуться на обычный экран. Безопасно повторять. */
void TerminalLeave(void);

void TerminalClear(void);

/* Размер окна; при ошибке возвращает 0 и подставляет 80x24. */
int TerminalSize(int *cols, int *rows);

#endif /* TERMINAL_H */
