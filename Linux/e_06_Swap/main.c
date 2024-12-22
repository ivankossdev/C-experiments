#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include "shape.h"
#include "font.h"

int main(int argc, char* argv[]) {
    char * str;
    unsigned char * simvol;

    system("clear");

    for(int i = 0; i < 10; i++){
        simvol = GetSimvolArray(i + '0');
        str = PrintBits(simvol, 8);
        printf("%s", str);
		simvol = Reverse(simvol, 8);
        str = PrintBits(simvol, 8);
        printf("%s", str);
    }
    free(str); free(simvol);

	return 0;
} 