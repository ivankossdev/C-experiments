#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include "shape.h"
#include "font.h"
#include "display.h"
#include "exp_func.h"


void PrintSimvUtf_8_16(char *str){
    int i = 0;
    do{
        if(ChecktDubleChar(str[i])){
            unsigned short int arrNum = 0;
            arrNum |=  str[i] << 8; i++; 
            arrNum |= str[i] & 0xff;
            printf("%x\n", arrNum);
            PrintFig(GetCyrilicArray(arrNum));
        }
        else{
            PrintFig(GetLatlArray(str[i]));
        }
        i++;
    }while(str[i] != '\0');
}

void PrintSimvReverseUtf_8_16(char * str){
    /* Читаем строку с последнего символа */
    int lenStr = (int)strlen(str) - 1; 
    do{
        /* Проверяем символ на наличие битов 0b11000000 */

        if(ChecktDubleChar(str[lenStr])){
            unsigned short int arrNum = 0;
            lenStr--;
            arrNum |= str[lenStr] << 8; 
            arrNum |= str[lenStr + 1] & 0xff;
            printf("%x\n", arrNum);
            PrintFig(GetCyrilicArray(arrNum));
        }
        else{
            PrintFig(GetLatlArray(str[lenStr]));
        }
        
    }while(lenStr--);
}

int main(int argc, char* argv[]) {
    system("clear");
    int i = 138, c0 = 0, c1 = 0, c2 = 0; 
    c2 = (i / 100) | 0x30;
    c1 = (i / 10 % 10) | 0x30; 
    c0 = (i % 10) | 0x30;
    char str[256] = {'\0'};
    sprintf(str, "%c%c%c",c2, c1, c0);
    TestRunString(str);
    // PrintSimvUtf_8_16(str);
    // printf("0x%x\n", '\\');
	return 0;
} 
