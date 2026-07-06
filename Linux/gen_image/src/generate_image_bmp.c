#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH  640
#define HEIGHT 480

#pragma pack(push, 1)
typedef struct {
    char signature[2];
    unsigned int fileSize;
    unsigned int reserved;
    unsigned int dataOffset;
} BMPHeader;

typedef struct {
    unsigned int headerSize;
    int width;
    int height;
    unsigned short planes;
    unsigned short bitsPerPixel;
    unsigned int compression;
    unsigned int imageSize;
    int xResolution;
    int yResolution;
    unsigned int colorsUsed;
    unsigned int importantColors;
} BMPInfoHeader;
#pragma pack(pop)

int main(void) {
    // Вычисляем размер строки с выравниванием по 4 байтам
    int bitsPerPixel = 24;
    int bytesPerPixel = bitsPerPixel / 8;
    int rowSize = (WIDTH * bytesPerPixel + 3) & ~3;          // выравнивание до 4 байт
    int imageSize = rowSize * HEIGHT;

    BMPHeader header = {
        {'B', 'M'},
        sizeof(BMPHeader) + sizeof(BMPInfoHeader) + imageSize,
        0,
        sizeof(BMPHeader) + sizeof(BMPInfoHeader)
    };

    BMPInfoHeader infoHeader = {
        sizeof(BMPInfoHeader),
        WIDTH,
        HEIGHT,
        1,
        bitsPerPixel,
        0,                                                  // no compression
        imageSize,                                          // можно указать реальный размер данных
        2835,                                             // ~72 DPI (стандарт)
        2835,
        0,
        0
    };

    FILE *file = fopen("image_640x480.bmp", "wb");
    if (!file) {
        perror("fopen failed");
        return 1;
    }

    fwrite(&header, sizeof(header), 1, file);
    fwrite(&infoHeader, sizeof(infoHeader), 1, file);

    // Записываем построчно, чтобы не держать всё изображение в стеке
    uint8_t row[rowSize];
    memset(row, 0, rowSize);                               // обнуляем паддинг

    uint8_t blue  = 0x7f;
    uint8_t green = 0x0f;
    uint8_t red   = 0xff;

    for (int y = 0; y < HEIGHT; ++y) {
        // Заполняем строку BGR
        for (int x = 0; x < WIDTH; ++x) {
            int idx = x * bytesPerPixel;
            row[idx]     = blue;   // B
            row[idx + 1] = green;  // G
            row[idx + 2] = red;    // R
            // row[idx+3..] уже обнулены как паддинг
        }
        fwrite(row, rowSize, 1, file);
    }

    fclose(file);
    return 0;
}
