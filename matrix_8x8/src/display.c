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


void InsertLastBitToNextSeg(int row, int col, unsigned char * nextCol){
    if(!nextCol) return;

    int nx = 0;
    for(int a = row; a < col; a++) {
        if((a + 1) < col) displayNew[a + 1] |= (unsigned char)(nextCol[nx] << 7);
        nx++;
    }
}


void InsertStartBitSeg(void){
    for(int row = 0; row < DISPLAY_HEIGHT; row++){
        int first = row * BYTES_PER_ROW;
        int last = first + BYTES_PER_ROW - 1;
        displayNew[first] |= (unsigned char)((displayNew[last] & 1u) << 7);
    }
}


int CheckEndBit(unsigned char data){
    return (data & 0x01) ? 1 : 0;
}


int ShiftRightOneBit(bool stop, bool loop){
    int row = 0;
    int col = BYTES_PER_ROW;
    int count = DISPLAY_HEIGHT - 1;
    int exit = 0;

    do{
        int _col = row + col;
        int lastSegment = _col - 1;
        int nx = 0;

        /* Буфер сдвига  */
        unsigned char shiftBuffer[BYTES_PER_ROW];

        /* Сдвиг вправо по 1 биту построчно _col - сегмент (колонка), row - строка */
        for(int i = row; i < _col; i++) {
            shiftBuffer[nx] = (unsigned char)CheckEndBit(displayNew[i]);
            displayNew[i] = displayNew[i] >> 1;
            row++; nx++;
        }

        /* Переносит Bit[1]_last -> Bit[7]_next*/
        InsertLastBitToNextSeg(row - col, _col, shiftBuffer);
        /* Переносит (копирует) последний бит массива на нулевой display[0] |= disply[3] & 1 */
        if(loop) InsertStartBitSeg();

        /* Проверяет достигла ли строка x = 31 */
        if(stop && CheckEndBit(displayNew[lastSegment])) exit = 1;
    }while(count--);

    return exit;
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


void ShiftLongString(char *str) {
    int len = (int)strlen(str);
    int pos = len;
    unsigned char tmp[8] = {0};
    TCrd cord = {0, 0};

    while (pos > 0) {
        while (pos > 0 && ((str[pos - 1] & 0xC0) == 0x80)) pos--;
        if (pos == 0) break;
        unsigned char first = str[pos - 1];
        int char_len = 1;
        if ((first & 0xE0) == 0xC0) char_len = 2;
        else if ((first & 0xF0) == 0xE0) char_len = 3;
        else if ((first & 0xF8) == 0xF0) char_len = 4;
        if (pos - char_len < 0) break;

        unsigned char *fig = NULL;
        int width = 0;
        unsigned short arrNum = 0;

        if (char_len == 1) {
            fig = GetLatlArray(str[pos - 1]);
            width = GetWidthShapeSegment(fig) + 1;
        } else if (char_len == 2) {
            arrNum = ((str[pos - 2] & 0xFF) << 8) | (str[pos - 1] & 0xFF);
            fig = GetCyrilicArray(arrNum);
            width = GetWidthShapeSegment(fig) + 1;
        } else {
            fig = GetLatlArray(' ');
            width = 1;
        }

        if (fig) {
            for (int w = 0; w < width; w++) {
                for (int i = 0; i < 8; i++) {
                    tmp[i] = ((fig[i] >> w) & 1) << 7;
                }
                InsertShapeToDisplay(&cord, tmp, 8, DOT_ON);
                ShiftRightOneBit(STOP, LOOP_OFF);
                ShowDisplayNew();      // теперь только перерисовка
                usleep(50000);         // можно уменьшить задержку для плавности
                // system("clear");    // УБРАТЬ!
            }
        }
        pos -= char_len;
    }
}


void ClearDisplay(void){
    memset(displayNew, 0, sizeof displayNew);
}