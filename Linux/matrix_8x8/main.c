#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include "shape.h"
#include "font.h"
#include "display.h"

typedef struct{
    int x;
    int y;
} TCrd;

void InsertToDisplay(TCrd * crd){
    displayNew[crd->y * COLUMN] |= 0x01 << (7 - crd->x);
}

int main(int argc, char* argv[]) {
    system("clear");

    TCrd dot;
    dot.x = 1; dot.y = 3;
    InsertToDisplay(&dot);

    dot.x = 4; dot.y = 7;
    InsertToDisplay(&dot);
    PrintDisplayNew(displayNew);

	return 0;
} 
