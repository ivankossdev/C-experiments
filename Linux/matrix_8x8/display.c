#include "display.h"
#include "shape.h"
#include <stdbool.h>

unsigned char displayNew[SIZE] = {
    0b11100000, 0b00000000, 0b00000000, 0b10000000,
    0b11100000, 0b00000000, 0b00000000, 0b11000000,
    0b11100000, 0b00001111, 0b11110000, 0b11100000,
    0b00000000, 0b00001000, 0b00010000, 0b11000000,
    0b00000000, 0b00001000, 0b00010000, 0b10000000,
    0b00000000, 0b00001111, 0b11110000, 0b00000111,
    0b00000000, 0b00000000, 0b00000000, 0b00000111,
    0b00000000, 0b00000000, 0b00000000, 0b00000111     
}; 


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

char * CreateString(unsigned char myInt){
    char buffer[2] = {'\0'}; 
    char * outData = calloc(9, sizeof(unsigned char));

    for(int item = 7; item >=0; item--){
        if(myInt >> item & 1) { sprintf(buffer, "*"); strncat(outData, buffer, 1);}
        else { sprintf(buffer, "."); strncat(outData, buffer, 1); };
    }
    return outData;
}

void PrintDisplayNew(unsigned char * dsp){
    printf("\n");
    int c = 1;
    for(int i = 0; i < SIZE; i++){
        printf("%s ", CreateString(dsp[i]));
        c++;
        if(c > 4) {
            c = 1;
            printf("\n");
        }
    }
    printf("\n");
}