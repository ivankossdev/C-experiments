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

void InsertDotToDisplay(TCrd * crd){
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

unsigned char fig0[3] = {
    0b10010000,
    0b11100000,
    0b10010000
};

void InsertShapeToDisplay(TCrd * crd, unsigned char * arr, int cArr){
    int c = LeftShiftArray(arr, cArr);
    for(int iYcoord = 0; iYcoord < cArr; iYcoord++){
        
        for(int shXcoord = 7; shXcoord >= 0; shXcoord--){
            int temp = crd->x;
            if((* (arr + iYcoord) >> shXcoord) & 1) { 
                crd->x += shXcoord;
                InsertDotToDisplay(crd);
                printf("*");
                crd->x = temp;
            }
            else{
                printf("_");
            }
        }
        printf("\n");
        crd->y++;
    }
}

int main(int argc, char* argv[]) {
    system("clear");

    TCrd dot;
    dot.x = 0; dot.y = 4;
    InsertShapeToDisplay(&dot, fig0, 3);
    PrintDisplayNew(displayNew);
    // InsertDotToDisplay(&dot);

    // dot.x = 25; 
    // InsertDotToDisplay(&dot);

    // PrintDisplayNew(displayNew);

	return 0;
} 
