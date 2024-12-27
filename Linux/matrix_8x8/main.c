#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include "shape.h"
#include "font.h"
#include "display.h"

unsigned char display[4][8] = {
    {0b11100000, 0b11100000, 0b11100000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000}, 
    {0b00000000, 0b00000000, 0b00001111, 0b00001000, 0b00001000, 0b00001111, 0b00000000, 0b00000000}, 
    {0b00000000, 0b00000000, 0b11110000, 0b00010000, 0b00010000, 0b11110000, 0b00000000, 0b00000000}, 
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000111, 0b00000111, 0b00000111}
}; 

unsigned char displayNew[32] = {
    0b11100000, 0b00000000, 0b00000000, 0b00000000,
    0b11100000, 0b00000000, 0b00000000, 0b00000000,
    0b11100000, 0b00001111, 0b11110000, 0b00000000,
    0b00000000, 0b00001000, 0b00010000, 0b00000000,
    0b00000000, 0b00001000, 0b00010000, 0b00000000,
    0b00000000, 0b00001111, 0b11110000, 0b00000111,
    0b00000000, 0b00000000, 0b00000000, 0b00000111,
    0b00000000, 0b00000000, 0b00000000, 0b00000111     
}; 

void func1(unsigned char disp[][8]){
    for(int i = 0; i < 4; i++){
        printf("%s\n", PrintBits((unsigned char *)disp [i], 8));
    }
}

void func2(int x, unsigned char disp[]){
    unsigned char * t = calloc(8, sizeof(unsigned char));
    for(int i = 0; i < 4; i++){
        t = Rotate(&disp [x * i], 8);
        printf("%s\n", PrintBits(Rotate(t, 8), 8));
    }
    free(t);
}

int main(int argc, char* argv[]) {
    system("clear");
    // func1(display);
    func2(8, &display[0][0]);
    // PrintString("g", false);
	return 0;
} 
