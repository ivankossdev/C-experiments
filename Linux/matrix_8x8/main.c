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

int main(int argc, char* argv[]) {
    system("clear");

    TCrd dot;
    PrintDisplayNew(displayNew);

    usleep(100000);
    system("clear");

    for(int i = 0; i < 27; i++){    
        dot.x = i; dot.y = 3;
        InsertShapeToDisplay(&dot, fig1, 3, true); 
        PrintDisplayNew(displayNew);
        InsertShapeToDisplay(&dot, fig1, 3, false); 
        if(i < 26){
            usleep(100000);
            system("clear");
        }
    }
    usleep(100000);
    system("clear");
    for(int i = 26; i >= 0; i--){    
        dot.x = i; dot.y = 3;
        InsertShapeToDisplay(&dot, fig1, 3, true); 
        PrintDisplayNew(displayNew);
        InsertShapeToDisplay(&dot, fig1, 3, false); 
        if(i > 0){
            usleep(100000);
            system("clear");
        }
    }

	return 0;
} 
