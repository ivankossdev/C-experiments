#ifndef SOURCES_H
#define SOURCES_H

#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define SOURCES_MAX 32
#define SOURCE_ID_MAX 32
#define SOURCE_NAME_MAX 200
/* 18 ASCII-символов + '\0': подпись не наезжает на заголовок в кадре 60. */
#define SOURCE_SHORT_MAX 19
#define SOURCE_DEFAULT_ID "default"
#define SOURCE_SYSTEM_INDEX UINT_MAX
#define SOURCE_SYSTEM_LABEL "SYSTEM"

typedef struct {
    unsigned int card;
    unsigned int device;
    bool busy;
    char id[SOURCE_ID_MAX];          /* plughw:C,D */
    char name[SOURCE_NAME_MAX];      /* карта - PCM для меню и --list */
    char short_name[SOURCE_SHORT_MAX]; /* ASCII-имя для шапки кадра */
} Source;

typedef struct {
    Source items[SOURCES_MAX];
    size_t count;
} SourceList;

/*
 * Разбирает содержимое /proc/asound/cards и /proc/asound/pcm.
 * Учитываются только capture-устройства. Возвращает 0 при успехе.
 */
int SourcesParse(const char *cards_text, const char *pcm_text,
                 SourceList *list, char *err, size_t err_size);

/* Читает /proc/asound и отмечает занятые capture-устройства. */
int SourcesLoad(SourceList *list, char *err, size_t err_size);

/* Печатает список: пункт 0 (default) и найденные устройства. */
void SourcesPrint(FILE *out, const SourceList *list);

typedef enum {
    SOURCE_SELECT_OK = 0,
    SOURCE_SELECT_INVALID = 1,
    SOURCE_SELECT_BUSY = 2
} SourceSelectResult;

/*
 * Возвращает ID устройства и короткую подпись для номера из --list.
 * Номер 0 — default, 1..count — устройства списка.
 */
SourceSelectResult SourcesSelect(const SourceList *list, unsigned int index,
                                 const char **device_id, const char **label,
                                 char *err, size_t err_size);

/*
 * Интерфейс выбора источника: печатает список и читает номер из in.
 * Пустая строка или EOF выбирают 0; неверный или занятый источник
 * приводят к повторному запросу. Возвращает 0 при успехе.
 */
int SourcesChoose(const SourceList *list, FILE *in, FILE *out,
                  unsigned int *index, char *err, size_t err_size);

#endif /* SOURCES_H */
