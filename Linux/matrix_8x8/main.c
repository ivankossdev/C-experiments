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

    TCrd crd_fig1;
    PrintDisplayNew(displayNew);

    usleep(100000);
    system("clear");

    for(int i = 0; i < 27; i++){    
        crd_fig1.x = i; crd_fig1.y = 3;
        InsertShapeToDisplay(&crd_fig1, fig1, 3, true); 
        PrintDisplayNew(displayNew);
        InsertShapeToDisplay(&crd_fig1, fig1, 3, false); 
        if(i < 26){
            usleep(100000);
            system("clear");
        }
    }
    usleep(100000);
    system("clear");
    for(int i = 26; i >= 0; i--){    
        crd_fig1.x = i; crd_fig1.y = 3;
        if(i < 13) crd_fig1.y = 2;
        InsertShapeToDisplay(&crd_fig1, fig1, 3, true); 
        PrintDisplayNew(displayNew);
        InsertShapeToDisplay(&crd_fig1, fig1, 3, false); 
        if(i > 0){
            usleep(100000);
            system("clear");
        }
    }

	return 0;
} 
