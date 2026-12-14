#include "utf8.h"

int Utf8Decode(const char *text, uint32_t *codepoint){
    if(!text || !codepoint) return -1;

    const unsigned char *s = (const unsigned char *)text;
    unsigned char first = s[0];

    if(first == 0) return 0;
    if(first < 0x80){
        *codepoint = first;
        return 1;
    }

    int length;
    uint32_t value;
    uint32_t minimum;

    if((first & 0xE0) == 0xC0){
        length = 2;
        value = first & 0x1F;
        minimum = 0x80;
    } else if((first & 0xF0) == 0xE0){
        length = 3;
        value = first & 0x0F;
        minimum = 0x800;
    } else if((first & 0xF8) == 0xF0){
        length = 4;
        value = first & 0x07;
        minimum = 0x10000;
    } else {
        return -1;
    }

    for(int i = 1; i < length; i++){
        unsigned char next = s[i];
        if(next == 0) return -1;              /* оборванная последовательность */
        if((next & 0xC0) != 0x80) return -1;  /* не continuation-байт */
        value = (value << 6) | (next & 0x3F);
    }

    if(value < minimum) return -1;                       /* overlong */
    if(value > 0x10FFFF) return -1;                       /* вне Unicode */
    if(value >= 0xD800 && value <= 0xDFFF) return -1;     /* surrogate */

    *codepoint = value;
    return length;
}
