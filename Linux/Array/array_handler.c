#include <stdio.h>
#include "array_handler.h"

char pic[yR][xR] = {0};

void PrintObj(void){
    int i;

    for(i = 0; i < yR; i++){
        printf("%s\n", pic[i]);
    }
}

void Filling(int _y, int _x, char simv, int row){
    int x, y, endString, inX, inY;

    endString = _x - 1;

    // Âíóòðåííèå êîîðäèíàòû ïîëÿ áåç ðàìêè
    if(row == 0){

        inY = _y - 1;
    }
    else{
        // Óñòàíîâêàñòðîêè äëÿ çàêðàøèâàíèÿ ñâåðõó
        inY = row + 1;
    }

    inX = _x - 2;

    for(y = 1; y < inY; y++){

        for(x = 1; x < inX; x++ ){

            pic[y][x] = simv;
            if (x == endString) pic[y][x] = '\0';
        }
    }
}

void InitFrame(int _y, int _x){
    int x, y, endString;

    endString = _x - 1;

    for(y = 0; y < _y; y++){
        // Init string in array
        for(x = 0; x < _x; x++ ){
            if(y == 0 || y == _y - 1 || x == 0 || x == endString - 1){
                pic[y][x] = '#';
            }
            else{
                pic[y][x] = ' ';
            }

            if (x == endString) pic[y][x] = '\0';
        }
    }
}