#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include "shape.h"
#include "font.h"
#include "display.h"
#include "exp_func.h"


void PrintSimvReverseUtf_8_16(char *str) {

    int len = (int)strlen(str);
    int pos = len;

    while (pos > 0) {

        while (pos > 0 && ((str[pos - 1] & 0xC0) == 0x80)) pos--;
        
        if (pos == 0) break;
        unsigned char first = str[pos - 1];
        int char_len = 1;
        if ((first & 0xE0) == 0xC0) char_len = 2;
        else if ((first & 0xF0) == 0xE0) char_len = 3;
        else if ((first & 0xF8) == 0xF0) char_len = 4;
        if (pos - char_len < 0) break;

        if (char_len == 1) {
            PrintFig(GetLatlArray(str[pos - 1]));
        } else if (char_len == 2) {
            unsigned short arrNum = ((str[pos - 2] & 0xFF) << 8) | (str[pos - 1] & 0xFF);
            printf("%x\n", arrNum);
            PrintFig(GetCyrilicArray(arrNum));
        } else {
            // Для других длин — пропуск или вывод пробела
            PrintFig(GetLatlArray(' '));
        }
        pos -= char_len;
    }
}



int main(int argc, char* argv[]) {
    system("clear");
    int i = 123, c0 = 0, c1 = 0, c2 = 0; 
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
