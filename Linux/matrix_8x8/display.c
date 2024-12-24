#include "display.h"



void PrintString(char str[]){

    int i = 0;
    unsigned char * simvol;
    system("clear");
    do{
        simvol = GetSimvolArray(str[i]);
        printf("%s", PrintBits(simvol, 8));
        sleep(1);
        system("clear");
        i++;
    }while(str[i] != '\0');
    free(simvol);
}

void DiplayIni(){
    
}