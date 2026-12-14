#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdbool.h>

/* Геометрия дисплея: 4 сегмента по 8x8, выложенные в строку. */
#define DISPLAY_WIDTH 32
#define DISPLAY_HEIGHT 8
#define BYTES_PER_ROW (DISPLAY_WIDTH / 8)
#define SIZE (DISPLAY_HEIGHT * BYTES_PER_ROW)

/* Ширина пустого глифа: пробел и неизвестные кодовые точки.
   Полное знакоместо (8 колонок) оставляло бы слишком большой пропуск. */
#define BLANK_GLYPH_WIDTH 4

typedef struct{
    int x;
    int y;
} TCrd;

extern unsigned char displayNew[SIZE];
void ShowDisplayNew(void);
void InsertDotToDisplay(TCrd * crd, bool dotOn);
void ShiftLeftOneBit(void);
void ShiftLongString(const char * str, unsigned int delay_ms);
void ClearDisplay(void);
int GetWidthShapeSegment(const unsigned char * fig);

#endif /* DISPLAY_H */
