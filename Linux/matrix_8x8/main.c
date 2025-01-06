#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include "shape.h"
#include "font.h"
#include "display.h"


unsigned char fig1[3] = {
    0b00011000,
    0b00111100,
    0b01111110
};

void MoveAndPrintShape(TCrd * crd_, unsigned char * shape, int cntShape){
    InsertShapeToDisplay(crd_, shape, cntShape, true); 
    PrintDisplayNew(displayNew);
    InsertShapeToDisplay(crd_, shape, cntShape, false); 
}

int main(int argc, char* argv[]) {
    system("clear");

    TCrd crd_fig1;
    PrintDisplayNew(displayNew);
    usleep(100000);

    for(int c = 0; c < 3; c++){
        for(int i = 32; i >= 0; i--){    
            crd_fig1.x = i; crd_fig1.y = 0;
            MoveAndPrintShape(&crd_fig1, GetSimvolArray(c + '0'), 8);
            if(i > 0){
                usleep(100000);
            }
        }
    }

	return 0;
} 
