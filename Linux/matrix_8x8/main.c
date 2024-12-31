#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include "shape.h"
#include "font.h"
#include "display.h"

unsigned char displayNew[32] = {
    0b11100000, 0b00000000, 0b00000000, 0b10000000,
    0b11100000, 0b00000000, 0b00000000, 0b11000000,
    0b11100000, 0b00001111, 0b11110000, 0b11100000,
    0b00000000, 0b00001000, 0b00010000, 0b11000000,
    0b00000000, 0b00001000, 0b00010000, 0b10000000,
    0b00000000, 0b00001111, 0b11110000, 0b00000111,
    0b00000000, 0b00000000, 0b00000000, 0b00000111,
    0b00000000, 0b00000000, 0b00000000, 0b00000111     
}; 

char * CreateString(unsigned char myInt){
    char buffer[2] = {'\0'}; 
    char * outData = calloc(9, sizeof(unsigned char));

    for(int item = 7; item >=0; item--){
        if(myInt >> item & 1) { sprintf(buffer, "*"); strncat(outData, buffer, 1);}
        else { sprintf(buffer, "."); strncat(outData, buffer, 1); };
    }
    return outData;
}



int main(int argc, char* argv[]) {
    system("clear");
    printf("\n");
    int c = 1;
    for(int i = 0; i < 32; i++){
        printf("%s", CreateString(displayNew[i]));
        c++;
        if(c > 4) {
            c = 1;
            printf("\n");
        }
    }
    printf("\n");
	return 0;
} 
