#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include "shape.h"
#include "font.h"
#include "display.h"


unsigned char fig1[8] = {
    0b00001000,
    0b00001100,
    0b01111110,
    0b01111111,
    0b01111110,
    0b00001100,
    0b00001000,
    0b00000000
};

void PrintFig(unsigned char * fig){
    for(int i = 0; i < 8; i++)
        printf("%s\n", CreateString(fig[i]));
    printf("\n");
}

void TestShiftOneShape(void){
    TCrd crd;
    
    for(int i = 32; i >= 0; i--){    
        crd.x = i; crd.y = 0;
        ShowDisplayAndClear(&crd, fig1, 8);
        if(i == 16){
            for(int _i = 0; _i < 8; _i++){
                fig1[_i] = ReverseChar(fig1[_i]);
            }
        }
        if(i > 0){
            usleep(80000);
            system("clear");
        }
    }
}

void TestRunString(char str[]){
    /* Скрываем курсор */
    system("echo \e[?25l"); 

    printf("\033[10d \033[10G hello led\n");
    sleep(2);
    system("clear");
    ShiftLongString(str); // "0123456789 .-:"

    int c = 0;
    do{
        ShowDisplayNew();
        if(c >= 30) { usleep(500000); system("clear"); break; }
        usleep(80000);
        system("clear");
        c++;
    }while(ShiftRightOneBit(NOT_STOP, LOOP_OFF) != 1);

    ClearDisplay();
    TestShiftOneShape();
    /* Показываем курсор */
    system("echo \e[?25h");
}

void PrintAndHideString(char *str){
    
    int row = 1, col = 0;
    /* очищаем экран */ 
    printf("\033[2J");
    /* Переносим курсор в домашнюю позицию */
    printf("\033[H");
    /* Скрываем курсор */
    printf("\033[?25l");
    printf("%s\n", str);
    usleep(250000);
    for(int i = 0; i <= (int)strlen(str); i++){
        printf("\033[%d;%dH*\n", row, col + i);
        usleep(100000);
    }
    for(int i = 0; i <= (int)strlen(str); i++){
        printf("\033[%d;%dH \n", row, col + i);
        usleep(100000);
    }
    /* Показываем курсор */
    printf("\033[?25h");
}

int main(int argc, char* argv[]) {
    // system("clear");
    // TestRunString("0123456789 .-:");
    PrintAndHideString("hello led");
	return 0;
} 

//    \033[#A передвинуть курсор вверх на # строк
//    \033[#B передвинуть курсор вниз на # строк
//    \033[#С передвинуть курсор вправо на # столбцов
//    \033[#D передвинуть курсор влево на # столбцов
//    \033[#E передвинуть курсор вниз на # строк и поставить в начало строки
//    \033[#F передвинуть курсор вверх на # строк и поставить в начало строки
//    \033[#G переместить курсор в указанный столбец текущей строки
//    \033[#;#H задает абсолютные координаты курсора (строка, столбец)
//    \033]2;BLA_BLA\007   Заголовок окна xterm...