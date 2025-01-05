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
    dot.x = 0; dot.y = 0;
    InsertShapeToDisplay(&dot, fig0, 3, true);

    dot.x = 5; dot.y = 3;
    InsertShapeToDisplay(&dot, fig1, 3, true); 
    PrintDisplayNew(displayNew);

    dot.x = 5; dot.y = 3;
    InsertShapeToDisplay(&dot, fig1, 3, false); 
    PrintDisplayNew(displayNew);

    dot.x = 20; dot.y = 3;
    InsertShapeToDisplay(&dot, fig1, 3, true); 
    PrintDisplayNew(displayNew);

	return 0;
} 
