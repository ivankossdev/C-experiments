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
    char buffer[2] = {'\0'}; 
    char * outData = calloc(9, sizeof(unsigned char));

    for(int item = 7; item >=0; item--){
        if(myInt >> item & 1) { sprintf(buffer, "@"); strncat(outData, buffer, 1);}
        else { sprintf(buffer, "."); strncat(outData, buffer, 1); };
    }
    return outData;
}


void ShowDisplayNew(void){
    printf("\n");
    int c = 1;
    for(int i = 0; i < SIZE; i++){
        printf("%s", CreateString(displayNew[i]));
        c++;
        if(c > 4) {
            c = 1;
            printf("\n");
        }
    }
    printf("\n");
}

void InsertDotToDisplay(TCrd * crd, bool dotOn){
    int xCoord = 7 - crd->x; 

    if(crd->x < 8){
        if(dotOn)
            displayNew[crd->y * COLUMN] |= 0x01 << (xCoord);
        else
            displayNew[crd->y * COLUMN] &= ~(0x01 << (xCoord));
    }
    else if(crd->x >= 8 && crd->x < 16){
        if(dotOn)
            displayNew[crd->y * COLUMN + 1] |= 0x01 << (xCoord + 8);
        else 
            displayNew[crd->y * COLUMN + 1] &= ~(0x01 << (xCoord + 8));
    }
    else if(crd->x >= 16 && crd->x < 24){
        if(dotOn)
            displayNew[crd->y * COLUMN + 2] |= 0x01 << (xCoord + 16);
        else
            displayNew[crd->y * COLUMN + 2] &= ~(0x01 << (xCoord + 16));
    }
    else if(crd->x >= 24 && crd->x < 32){
        if(dotOn)
            displayNew[crd->y * COLUMN + 3] |= 0x01 << (xCoord + 24);
        else
            displayNew[crd->y * COLUMN + 3] &= ~(0x01 << (xCoord + 24));
    }
}


void InsertShapeToDisplay(TCrd * crd, unsigned char * arr, int cArr, bool insert){
    unsigned char * shArr = calloc((size_t)cArr, sizeof(unsigned char));
    shArr = LeftShiftArray(arr, cArr);
    int tempY = crd->y;
    for(int iYcoord = 0; iYcoord < cArr; iYcoord++){
        int xPosition = 0;
        for(int shXcoord = 7; shXcoord >= 0; shXcoord--){
            int tempX = crd->x;
            crd->x += xPosition;
            if((* (shArr + iYcoord) >> shXcoord) & 1) { InsertDotToDisplay(crd, insert); }
            crd->x = tempX;
            xPosition++;
        }
        crd->y++;
    }
    crd->y = tempY;
    free(shArr);
}


void ShowDisplayAndClear(TCrd * crd_, unsigned char * shape, int cntShape){
    InsertShapeToDisplay(crd_, shape, cntShape, DOT_ON); 
    ShowDisplayNew();
    InsertShapeToDisplay(crd_, shape, cntShape, DOT_OFF); 
}

int GetWidthShapeSegment(unsigned char * fig){
    int shift = 0;
    while(1){
        for(int i = 0; i < 8; i++){
            if((fig[i] << shift) & 0b10000000) return 8 - shift;
        }
        shift++;
        if (shift >= 8) return 8; 
    }
}

void InsertStringToDisplay(TCrd * crd_ ,char * str){
    /* Вставляет сторку по кординатам x y*/
    int i = 0;
    do{
        InsertShapeToDisplay(crd_, GetLatlArray(str[i]), 8, DOT_ON); 
        /* Ширина символов */
        crd_->x = GetWidthShapeSegment(GetLatlArray(str[i])) + 1;
        i++;
    }while(str[i] != '\0');
}


void InsertLastBitToNextSeg(int row, int col, unsigned char * nextCol){
    int nx = 0;
    for(int a = row; a < col; a++) {
        if((a + 1) < col) displayNew[a + 1] |= (nextCol[nx] << 7);
        nx++;
    }
}


void InsertStartBitSeg(void){
    int index = 4; int countDisplay = 0; int count = 3;
    do{
        if(countDisplay > 28) break;
        displayNew[countDisplay] |= (displayNew[count] & 1) << 7;
        countDisplay += index; count += index;
    }while(true);
}


int CheckEndBit(unsigned char data){
    return (data & 0x01) ? 1 : 0;
}


int ShiftRightOneBit(bool stop, bool loop){
    int row = 0; int col = 4; int count = 7; 
    int exit = 0;
    do{
        int _col = row + col; int lastSegment = _col - 1;
        int nx = 0;

        /* Буфер сдвига  */
        unsigned char shiftBuffer[4];
        
        /* Сдвиг вправо по 1 биту построчно _col - сегмент (колонка), row - строка */
        for(int i = row; i < _col; i++) {
            shiftBuffer[nx] = CheckEndBit(displayNew[i]); 
            displayNew[i] = displayNew[i] >> 1;  
            row++; nx++;
        }

        /* Переносит Bit[1]_last -> Bit[7]_next*/
        InsertLastBitToNextSeg(row - col, _col, shiftBuffer);
        /* Переносит (копирует) последний бит массива на нулевой display[0] |= disply[3] & 1 */
        if(loop) InsertStartBitSeg();
        
        if(stop)
            /* Проверяет достигла ли строка x = 31 */
            if(CheckEndBit(displayNew[lastSegment])){ exit = 1; } 

        
    }while(count--);
    return exit;
}


int ChecktDubleChar(char ch){
    return (ch >> 8) & 1; 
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

void ShiftLongString(char * str){
    int countSimvols = (int)strlen(str) - 1; int _wSimvol = 0;
    unsigned char tmp[8] = {'\0'};
    TCrd cord;
    cord.x = 0; cord.y = 0; 
    bool utf_8 = true;
    
    /* Основной цикл чтения строки str */
    do{

        /* Проверка символа на UTF-16 */
        unsigned short int arrNum = 0;
        if(ChecktDubleChar(str[countSimvols])){
            countSimvols--;
            arrNum |= str[countSimvols] << 8; 
            arrNum |= str[countSimvols + 1] & 0xff;
            /* Устанавливаем ширину символа */
            _wSimvol = GetWidthShapeSegment(GetCyrilicArray(arrNum)) + 1;
            utf_8 = false;
        }
        else{
            /* Устанавливаем ширину символа */
            _wSimvol = GetWidthShapeSegment(GetLatlArray(str[countSimvols])) + 1;
        }
        
        for(int wSimvol  = 0; wSimvol < _wSimvol; wSimvol++){
            for(int i = 0; i < 8; i++){
                /* Создаем символ и откусываем Bit[0] ->  Bit[7] с каждым шагом цикла и вставляем в displayNew*/
                if(utf_8){
                    tmp[i] = ((GetLatlArray(str[countSimvols])[i] >> wSimvol) & 1) << 7;
                }
                else{
                    tmp[i] = ((GetCyrilicArray(arrNum)[i] >> wSimvol) & 1) << 7;
                }
            }
            
            InsertShapeToDisplay(&cord, tmp, 8, DOT_ON); 
            ShiftRightOneBit(STOP, LOOP_OFF);
            
            ShowDisplayNew();
            usleep(80000);
            system("clear");
        }
        utf_8 = true;
    }
    while(countSimvols--);
}


void ClearDisplay(void){
    int c = SIZE - 1;
    do{
        displayNew[c] = '\0';
    }while(c--);
}