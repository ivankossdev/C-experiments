#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define WIDTH 640
#define HEIGH 480

#pragma pack(push, 1)

// Структура заголовка файла BMP (14 байт)
typedef struct {
    char signature[2];            //Сигнатура файла (2 байта) - обычно "BM" (0x42 0x4D)
    unsigned int fileSize;        //Размер файла (4 байта) - размер всего файла в байтах
    unsigned int reserved;        //Зарезервированное поле (4 байта) - обычно равно 0
    unsigned int dataOffset;      //Смещение данных (4 байта) - смещение, с которого начинаются данные изображения
} BMPHeader;

// Структура заголовка информации BMP (40 байт)
typedef struct {
    unsigned int headerSize;      //Размер заголовка информации (4 байта) - обычно равен 40
    int width;                    //Ширина изображения в пикселях (4 байта)
    int height;                   //Высота изображения в пикселях (4 байта)
    unsigned short planes;        //Количество плоскостей (2 байта) - обычно равно 1
    unsigned short bitsPerPixel;  //Глубина цвета (2 байта) - количество бит на пиксель
    unsigned int compression;     //Сжатие (4 байта) - обычно 0 для несжатого изображения

    //Размер секции пиксельных данных (4 байта)
    //Если изображение несжато (то есть предыдущее поле установлено в 0), то здесь должен быть записан ноль
    unsigned int imageSize;

    int xResolution;              //Горизонтальное разрешение (4 байта) - количество пикселей на метр по горизонтали
    int yResolution;              //Вертикальное разрешение (4 байта) - количество пикселей на метр по вертикали

    unsigned int colorsUsed;      //Количество используемых цветов (4 байта) - 0 для максимально возможного количества цветов

    //Это количество важных цветов.
    //Если это значение равно 0 (как это обычно и бывает), то все цвета считаются важными
    unsigned int importantColors;
} BMPInfoHeader;

#pragma pack(pop)


void generate_image_data (FILE *file) {
    //Генерируем случайные данные для заполнения изображения
    uint8_t data[WIDTH * HEIGH * 3]; //Ширина * высота * количество каналов цвета

    printf ("size data array %d\n", (int)sizeof(data));
    printf ("%d\n", (int)(sizeof(BMPHeader) + sizeof(BMPInfoHeader)));

    for (int i = 0; i < sizeof(data); i += 3) {
        data[i] = 255;
        data[i + 1] = 32;
        data[i + 2] = 127;
    }

    // Записываем данные изображения в файл
    fwrite(data, sizeof(data), 1, file);
}

int main() {
    //Создаем и заполняем заголовок файла BMP
    BMPHeader header = {
        {'B', 'M'}, 
        sizeof(BMPHeader) + sizeof(BMPInfoHeader),
        0, 
        sizeof(BMPHeader) + sizeof(BMPInfoHeader)};

    //Создаем и заполняем заголовок информации BMP
    BMPInfoHeader infoHeader = { 
        sizeof(BMPInfoHeader), // headerSize
        WIDTH,                 // width
        HEIGH,                 // height
        1,                     // planes
        24,                    // bitsPerPixel
        0,                     // compression
        0,                     // imageSize
        2755,                  // xResolution
        2755,                  // yResolution
        0,                     // colorsUsed
        0                      // importantColors
     };

    //Создаем файл BMP
    FILE *file = fopen("image_640x480.bmp", "wb");

    //Записываем заголовки в файл
    fwrite(&header, sizeof(header), 1, file);
    fwrite(&infoHeader, sizeof(infoHeader), 1, file);

    generate_image_data(file);

    // Закрываем файл
    fclose(file);

    return 0;
}
