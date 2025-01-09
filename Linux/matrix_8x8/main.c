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


void TestShiftOneShape(void){
    TCrd crd;
    ShowDisplayNew(displayNew);
    usleep(100000);

    for(int c = 0; c < 5; c++){
        for(int i = 31; i >= 0; i--){    
            crd.x = i; crd.y = 0;
            ShowDisplayAndClear(&crd, GetSimvolArray(c + '0'), 8);
            if(i > 0){
                usleep(50000);
                system("clear");
            }
        }
        system("clear");
    }
}

int main(int argc, char* argv[]) {
    system("clear");
    // TestShiftOneShape();
    TCrd crd_str;
    crd_str.x = 0; crd_str.y = 0;
    InsertStringToDisplay(&crd_str, "01234");
    ShowDisplayNew(displayNew);
    
    usleep(250000);
    system("clear");

    for(int c = 0; c < 27; c++){
        if(ShiftOneStep()) {
            ShowDisplayNew(displayNew);
            break;
        }
        ShowDisplayNew(displayNew);
        if(c < 26){
            usleep(250000);
            system("clear");
        }
    }

	return 0;
} 
