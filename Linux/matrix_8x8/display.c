#include "display.h"
#include "shape.h"
#include <stdbool.h>


void PrintString(char str[], bool slp){

    int i = 0;
    unsigned char * simvol;
    system("clear");
    do{
        simvol = GetSimvolArray(str[i]);
        printf("%s", PrintBits(Rotate(simvol, 8), 8));
        if(slp){
            sleep(1);
            system("clear");
        }
        i++;
    }while(str[i] != '\0');
    free(simvol);
}
