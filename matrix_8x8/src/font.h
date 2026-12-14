#ifndef FONT_H
#define FONT_H

#include <stdint.h>

/* Возвращает 8 строк глифа для кодовой точки или пробел, если глифа нет. */
const unsigned char *GetGlyph(uint32_t codepoint);

#endif /* FONT_H */
