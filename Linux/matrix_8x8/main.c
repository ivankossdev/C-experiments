#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include "shape.h"
#include "font.h"
#include "display.h"


unsigned char fig1[8] = {
    0b00001000,
    0b00001100,
    0b01111110,
    0b01111111,
    0b01111110,
    0b00001100,
    0b00001000,
    0b00000000
};


void TestShiftOneShape(void){
    TCrd crd;
    
    for(int i = 32; i >= 0; i--){    
        crd.x = i; crd.y = 0;
        ShowDisplayAndClear(&crd, fig1, 8);
        if(i == 16){
            for(int _i = 0; _i < 8; _i++){
                fig1[_i] = ReverseChar(fig1[_i]);
            }
        }
        if(i > 0){
            usleep(200000);
            system("clear");
        }
    }
}

int main(int argc, char* argv[]) {
    system("clear");
    ShiftLongString("1234567890");
    TCrd crd_str;
    crd_str.x = 0; crd_str.y = 0;
    InsertStringToDisplay(&crd_str, "90061"); 

    int c = 0;
    do{
        ShowDisplayNew(displayNew);
        if(c > 32) { usleep(500000); system("clear"); break; }
        usleep(200000);
        system("clear");
        c++;
    }while(ShiftOneBit(NOT_STOP) != 1);

    ClearDisplay();
    TestShiftOneShape();

	return 0;
} 
