#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include "shape.h"
#include "font.h"
#include "display.h"

unsigned char fig0[3] = {
    0b00111000,
    0b00101000,
    0b00111000
};

unsigned char fig1[3] = {
    0b00111100,
    0b00000100,
    0b01111100
};

int main(int argc, char* argv[]) {
    system("clear");

    TCrd dot;
    dot.x = 0; dot.y = 5;
    InsertShapeToDisplay(&dot, fig0, 3);
    PrintDisplayNew(displayNew);

    dot.x = 5; dot.y = 5;
    InsertShapeToDisplay(&dot, fig1, 3);
    dot.x = 1, dot.y = 1;
    InsertDotToDisplay(&dot, false);
    PrintDisplayNew(displayNew);

    printf("\n");
    char * res = PrintBits(LeftShiftArray(fig1, 3), 3);
    printf("%s", res);
    free(res);

	return 0;
} 
