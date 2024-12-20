#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include "shape.h"
#include "font.h"

int main(int argc, char* argv[]) {
    const unsigned char array[8] = 
    { 
        0b00011111, 
        0b00000010, 
        0b00000100, 
        0b00000010, 
        0b00000001, 
        0b00010001, 
        0b00001110, 
        0b00000000 };
    char * str;

    unsigned char * rotateArray;
    printf("Original array\n\n");
    str = PrintBits((unsigned char * )array, 8);
    printf("%s", str);
    
    printf("Rotate array\n\n");
    rotateArray = Copy((unsigned char * )array, 8);

    for(int i = 0; i < 4; i++){
        rotateArray = Rotate(rotateArray, 8);
        str = PrintBits(rotateArray, 8);
        printf("%s", str);
    }
    
    free(rotateArray); 
    free(str);

	return 0;
} 