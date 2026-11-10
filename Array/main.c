#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "array_handler.h"


int main(int argc, char** argv) {

    int x, y, state, step, count;
    state = 1;
    count = 0; 

    while(1){

        if (state == 1){
            InitFrame(yR, xR);
            state = 2;
        }
        else if (state == 2){
            Filling(yR, xR, '+', 0);
            state = 3;
        }
        else if (state == 3){
            step = 1;
            do{
                Filling(yR, xR, ' ', step);
                step++;
                PrintObj();
                usleep(80000);
                system("clear");
                if (step == yR - 1) state = 1;
            } while (state == 3);
            Filling(yR, xR, '-', 0);
        }

        PrintObj();
        sleep(1);
        system("clear");
        count++;
        if(count > 3) {count = 0; break;}

    }
    return 0;
}