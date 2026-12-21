#ifndef SOURCES_H
#define SOURCES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define SOURCES_MAX 32
#define SOURCE_ID_MAX 32
#define SOURCE_NAME_MAX 160
#define SOURCE_SHORT_MAX 21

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

#endif /* SOURCES_H */
