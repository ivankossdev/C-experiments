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
                usleep(50000);
                system("clear");
            }
        }
        system("clear");
    }
}


int ShiftOneStep(void){
    unsigned char nextCol[4];
    int row = 0;
    int col = 4; 

    int count = 7;
    do{
        int _col = row + col;
        int nx = 0;

        for(int i = row; i < _col; i++) {
            unsigned char temp = displayNew[i];
            nextCol[nx] = displayNew[i] & 0x01;
            displayNew[i] = temp >> 1;  
            row++; nx++;
        }

        nx = 0;
        for(int i = row; i < _col; i++) {
            if(i < _col) displayNew[i + 1] |= nextCol[nx] << 7;
            nx++;
        }
        
    }while(count--);
        


    return 0;
}

int main(int argc, char* argv[]) {
    system("clear");

    TCrd crd_str;
    crd_str.x = 0; crd_str.y = 0;
    InsertStringToDisplay(&crd_str, "021");
    ShowDisplayNew(displayNew);

    ShiftOneStep();
    ShowDisplayNew(displayNew);

    ShiftOneStep();
    ShowDisplayNew(displayNew);

	return 0;
} 
