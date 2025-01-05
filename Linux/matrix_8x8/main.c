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
    0b00011000,
    0b00111100,
    0b01111110
};

int main(int argc, char* argv[]) {
    system("clear");

    TCrd dot;
    dot.x = 0; dot.y = 5;
    InsertShapeToDisplay(&dot, fig0, 3);
    PrintDisplayNew(displayNew);

    dot.x = 5; dot.y = 5;
    InsertShapeToDisplay(&dot, fig1, 3);
    dot.x = 9, dot.y = 7;
    InsertDotToDisplay(&dot, false);
    dot.x = 15, dot.y = 7;
    InsertDotToDisplay(&dot, true);   
    PrintDisplayNew(displayNew);

	return 0;
} 
