#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include "shape.h"
#include "font.h"
#include "display.h"

unsigned char display[4][8] = {
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000}, 
    {0b00000000, 0b00000000, 0b00001111, 0b00001000, 0b00001000, 0b00001111, 0b00000000, 0b00000000}, 
    {0b00000000, 0b00000000, 0b11110000, 0b00010000, 0b00010000, 0b11110000, 0b00000000, 0b00000000}, 
    {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000}
}; 

void func(int x, unsigned char disp[][x]){
    // system("clear");
    for(int i = 0; i < 4; i++){
        printf("%s\n", PrintBits((unsigned char *)disp [i], 8));
    }
}

int main(int argc, char* argv[]) {
    func(8, display);
    // PrintString("g", false);
	return 0;
} 