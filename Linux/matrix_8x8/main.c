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

int main(int argc, char* argv[]) {
    system("clear");
    // PrintFig((unsigned char *)simvol_n); 
    /* 1234567890 Aa Bb Cc Dd Ee Ff Gg Hh Ii Jj Kk Ll Mm Nn Oo Pp Rr Ss Tt Uu Vv Ww Xx Yy Zz */
    // TestRunString("1234567890 Aa Bb Cc Dd Ee Ff Gg Hh Ii Jj Kk Ll Mm Nn Oo Pp Rr Ss Tt Uu Vv Ww Xx Yy Zz");
    // "абвгдежзиклмнопрстуфхцчшщъьэюя";
    TestRunString("asd");
    char str[256] = "АБВygd";
    printf("Len str = %d sim\n", GetLenStr(str));
    PrintSimvUtf_8_16(str);
	return 0;
} 
