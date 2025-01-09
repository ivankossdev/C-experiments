#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include "shape.h"
#include "font.h"
#include "display.h"


unsigned char fig1[4] = {
    0b01111110,
    0b01000010,
    0b01000010,
    0b01111110
};


void TestShiftOneShape(void){
    TCrd crd;

    for(int i = 31; i >= 0; i--){    
        crd.x = i; crd.y = 2;
        ShowDisplayAndClear(&crd, fig1, 4);
        if(i > 0){
            usleep(200000);
            system("clear");
        }
    }
}

unsigned char ReverseChar(unsigned char ch){
    unsigned char rv;
    for(int i = 0, t = 7; i < 8; i++, t--){
        rv |= ((ch >> i) & 0x01) << t;
    }
    return rv;
}

int main(int argc, char* argv[]) {
    system("clear");
    TCrd crd_str;
    crd_str.x = 0; crd_str.y = 0;
    InsertStringToDisplay(&crd_str, "100");

    do{
        ShowDisplayNew(displayNew);
        usleep(200000);
        system("clear");
    }while(ShiftOneBit(true) != 1);

    ClearDisplay();
    TestShiftOneShape();

    printf("%s\n", CreateString(ReverseChar(0x01)));
    printf("%s\n", CreateString(ReverseChar(0x02)));
    printf("%s\n", CreateString(ReverseChar(0x0f)));
    printf("%s\n", CreateString(ReverseChar(0xf0)));

	return 0;
} 
