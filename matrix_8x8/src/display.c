#include "display.h"
#include "shape.h"
#include <stdbool.h>

unsigned char displayNew[SIZE] = {
    /*       0           1           2           3 */
    0b00000000, 0b00000000, 0b00000000, 0b00000000, 
    /*       4           5           6           7 */
    0b00000000, 0b00000000, 0b00000000, 0b00000000,
    /*       8           9          10          11 */
    0b00000000, 0b00000000, 0b00000000, 0b00000000, 
    /*      12          13          14          15 */
    0b00000000, 0b00000000, 0b00000000, 0b00000000,
    /*      16          17          18          19 */
    0b00000000, 0b00000000, 0b00000000, 0b00000000,
    /*      20          21          22          23 */
    0b00000000, 0b00000000, 0b00000000, 0b00000000,
    /*      24          25          26          27 */
    0b00000000, 0b00000000, 0b00000000, 0b00000000,
    /*      28          29          30          31 */
    0b00000000, 0b00000000, 0b00000000, 0b00000000     
}; 


char * CreateString(unsigned char myInt){
    char * outData = malloc(9);
    if(!outData) return NULL;

    for(int bit = 7; bit >= 0; bit--){
        outData[7 - bit] = ((myInt >> bit) & 1) ? '@' : '.';
    }
    outData[8] = '\0';
    return outData;
}


void ShowDisplayNew(void) {
    // Буфер для всего экрана: строки * (ширина + перевод строки) + завершающий ноль
    char buffer[DISPLAY_HEIGHT * (DISPLAY_WIDTH + 1) + 1];
    int pos = 0;

    for (int row = 0; row < DISPLAY_HEIGHT; row++) {
        for (int col = 0; col < BYTES_PER_ROW; col++) {
            unsigned char byte = displayNew[row * BYTES_PER_ROW + col];
            // Выводим биты слева направо (от старшего к младшему)
            for (int bit = 7; bit >= 0; bit--) {
                buffer[pos++] = (byte & (1 << bit)) ? '@' : '.';
            }
        }
        buffer[pos++] = '\n'; // переход на новую строку после каждой строки пикселей
    }
    buffer[pos] = '\0';

    // Возвращаем курсор в начало экрана и выводим буфер
    printf("\033[H");
    printf("%s", buffer);
    fflush(stdout); // сразу отправляем в терминал
}

void InsertDotToDisplay(TCrd * crd, bool dotOn){
    if(!crd) return;

    /* Точки за пределами дисплея просто не рисуются: это позволяет
       безопасно выводить частично видимые фигуры у краёв. */
    if(crd->x < 0 || crd->x >= DISPLAY_WIDTH ||
       crd->y < 0 || crd->y >= DISPLAY_HEIGHT) return;

    int index = crd->y * BYTES_PER_ROW + crd->x / 8;
    unsigned char mask = (unsigned char)(1u << (7 - (crd->x % 8)));

    if(dotOn)
        displayNew[index] |= mask;
    else
        displayNew[index] &= (unsigned char)~mask;
}


void InsertShapeToDisplay(TCrd * crd, unsigned char * arr, int cArr, bool insert){
    if(!crd || !arr || cArr <= 0) return;

    /* Координаты вызывающего не меняем: рисуем по локальной копии.
       InsertDotToDisplay сам отбрасывает точки за границами. */
    int baseX = crd->x;
    int baseY = crd->y;

    for(int row = 0; row < cArr; row++){
        int y = baseY + row;
        if(y < 0) continue;
        if(y >= DISPLAY_HEIGHT) break;

        for(int col = 0; col < 8; col++){
            if((arr[row] >> (7 - col)) & 1){
                TCrd dot = { baseX + col, y };
                InsertDotToDisplay(&dot, insert);
            }
        }
    }
}


void ShowDisplayAndClear(TCrd * crd_, unsigned char * shape, int cntShape){
    InsertShapeToDisplay(crd_, shape, cntShape, DOT_ON); 
    ShowDisplayNew();
    InsertShapeToDisplay(crd_, shape, cntShape, DOT_OFF); 
}

int GetWidthShapeSegment(unsigned char * fig){
    if(!fig) return 0;

    for(int shift = 0; shift < 8; shift++){
        for(int i = 0; i < 8; i++){
            if((fig[i] << shift) & 0x80) return 8 - shift;
        }
    }
    return 8;
}


/* Сдвиг всего изображения на один пиксель влево (к x = 0).
   Старший бит каждого байта переносится в младший бит предыдущего байта. */
void ShiftLeftOneBit(void){
    for(int row = 0; row < DISPLAY_HEIGHT; row++){
        int base = row * BYTES_PER_ROW;
        unsigned char carry = 0;

        for(int byte = BYTES_PER_ROW - 1; byte >= 0; byte--){
            unsigned char current = displayNew[base + byte];
            displayNew[base + byte] = (unsigned char)((current << 1) | carry);
            carry = (unsigned char)(current >> 7);
        }
    }
}


int ChecktDubleChar(char ch){
    return (ch & 0xE0) == 0xC0;
}


int GetLenStr(char *str){
    int i = 0, count = 0;
    do{
        if(ChecktDubleChar(str[i])){ i++; count++; }
        else{ count++; }
        i++;
    }while(str[i] != '\0');
    
    return count;
}


/* Длина UTF-8-последовательности по ведущему байту (1..4). */
static int Utf8SequenceLength(unsigned char first){
    if(first < 0x80) return 1;
    if((first & 0xE0) == 0xC0) return 2;
    if((first & 0xF0) == 0xE0) return 3;
    if((first & 0xF8) == 0xF0) return 4;
    return 1;
}


/* Ставит один столбец глифа в правый край дисплея.
   column = 0 — левый столбец глифа, width - 1 — правый. */
static void InsertGlyphColumn(unsigned char *fig, int width, int column){
    if(!fig || width <= 0) return;

    int bit = width - 1 - column;
    if(bit < 0 || bit >= 8) return;

    for(int row = 0; row < DISPLAY_HEIGHT; row++){
        if((fig[row] >> bit) & 1){
            TCrd dot = { DISPLAY_WIDTH - 1, row };
            InsertDotToDisplay(&dot, DOT_ON);
        }
    }
}


/* Прокручивает строку справа налево. Каждый столбец очередного глифа
   вставляется в правый край, затем всё изображение сдвигается влево. */
void ShiftLongString(char *str) {
    if(!str || !*str) return;

    for(int i = 0; str[i] != '\0'; ){
        int seqLen = Utf8SequenceLength((unsigned char)str[i]);
        int available = 0;

        while(available < seqLen && str[i + available] != '\0') available++;

        unsigned char *fig = NULL;
        if(seqLen == 1 && available == 1){
            fig = GetLatlArray(str[i]);
        } else if(seqLen == 2 && available == 2){
            unsigned short code = (unsigned short)(((unsigned char)str[i] << 8) |
                                                   (unsigned char)str[i + 1]);
            fig = GetCyrilicArray(code);
        } else {
            /* 3/4-байтовые символы и оборванные последовательности пока
               заменяем пробелом; нормальный декодер появится на этапе 3. */
            fig = GetLatlArray(' ');
        }
        i += available;

        int width = GetWidthShapeSegment(fig);
        if(width <= 0) continue;

        for(int column = 0; column < width; column++){
            ShiftLeftOneBit();
            InsertGlyphColumn(fig, width, column);
            ShowDisplayNew();
            usleep(50000);
        }

        /* Пустой столбец как межбуквенный интервал. */
        ShiftLeftOneBit();
        ShowDisplayNew();
        usleep(50000);
    }

    /* Даём строке полностью уехать за левый край. */
    for(int frame = 0; frame < DISPLAY_WIDTH; frame++){
        ShiftLeftOneBit();
        ShowDisplayNew();
        usleep(50000);
    }
}


void ClearDisplay(void){
    memset(displayNew, 0, sizeof displayNew);
}