#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include "shape.h"
#include "font.h"
    // { 
    //     0b00000000, 
    //     0b00000000, 
    //     0b00000000, 
    //     0b00000000, 
    //     0b00000000, 
    //     0b00000000, 
    //     0b00000000, 
    //     0b00000000 
    // };

unsigned char * GetSimvolArray(char num){
	unsigned char * simvol = calloc(8, sizeof(unsigned char));

	switch(num){
		case '0': simvol = Copy((unsigned char * )simvol_0, 8); break;
		case '1': simvol = Copy((unsigned char * )simvol_1, 8); break;
		case '2': simvol = Copy((unsigned char * )simvol_2, 8); break;
		case '3': simvol = Copy((unsigned char * )simvol_3, 8); break;
		case '4': simvol = Copy((unsigned char * )simvol_4, 8); break;
		case '5': simvol = Copy((unsigned char * )simvol_5, 8); break;
		case '6': simvol = Copy((unsigned char * )simvol_6, 8); break;
		case '7': simvol = Copy((unsigned char * )simvol_7, 8); break;
		case '8': simvol = Copy((unsigned char * )simvol_8, 8); break;
		case '9': simvol = Copy((unsigned char * )simvol_9, 8); break;
	}

    return simvol;
}

int main(int argc, char* argv[]) {
    char * str;
    system("clear");
    for(int i = 0; i < 10; i++){
        str = PrintBits(GetSimvolArray(i + '0'), 8);
        printf("%s", str);
    }
    free(str);

	return 0;
} 