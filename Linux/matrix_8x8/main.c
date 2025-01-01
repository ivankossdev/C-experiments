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
    int xCoord = 7 - crd->x; 

    if(crd->x < 8){
        displayNew[crd->y * COLUMN] |= 0x01 << (xCoord);
    }
    else if(crd->x >= 8 && crd->x < 16){
        displayNew[crd->y * COLUMN + 1] |= 0x01 << (xCoord + 8);
    }
    else if(crd->x >= 16 && crd->x < 24){
        displayNew[crd->y * COLUMN + 2] |= 0x01 << (xCoord + 16);
    }
    else if(crd->x >= 24 && crd->x < 32){
        displayNew[crd->y * COLUMN + 3] |= 0x01 << (xCoord + 24);
    }
    else{
        printf("%d\n", crd->x);
    }
}

int main(int argc, char* argv[]) {
    system("clear");

    TCrd dot;
    dot.x = 0; dot.y = 7;
    InsertToDisplay(&dot);

    dot.x = 25; 
    InsertToDisplay(&dot);

    PrintDisplayNew(displayNew);

	return 0;
} 
