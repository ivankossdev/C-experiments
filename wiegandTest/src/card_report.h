#ifndef CARD_REPORT_H
#define CARD_REPORT_H

/* Печатает подробный отчёт по полному 24-hex коду карты.
 * Возвращает 0 при успехе, -1 при ошибке (невалидный вход, parity). */
int card_report_full(const char *full_hex);

/* Печатает компактный код и соответствующий полный.
 * Возвращает 0 при успехе, -1 при ошибке. */
int card_report_compact(const char *compact_hex);

#endif /* CARD_REPORT_H */