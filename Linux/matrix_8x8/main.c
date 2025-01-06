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

    for(int c = 0; c < 10; c++){
        for(int i = 31; i >= 0; i--){    
            crd.x = i; crd.y = 0;
            ShowDisplayAndClear(&crd, GetSimvolArray(c + '0'), 8);
            if(i > 0){
                usleep(100000);
            }
        }
    }
}

void InsertStringToDisplay(TCrd * crd ,char * str){

}

int main(int argc, char* argv[]) {
    system("clear");
    TCrd crd_str;

    InsertStringToDisplay(&crd_str, "123");
	return 0;
} 
