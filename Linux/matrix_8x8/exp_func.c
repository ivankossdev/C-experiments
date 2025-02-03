#include "exp_func.h"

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

void PrintFig(unsigned char * fig){
    for(int i = 0; i < 8; i++)
        printf("%s\n", CreateString(fig[i]));
    printf("\n");
}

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
            usleep(80000);
            system("clear");
        }
    }
}

void TestRunString(char str[]){
    /* Скрываем курсор */
    system("echo \e[?25l"); 

    ShiftLongString(str); // "0123456789 .-:"

    int c = 0;
    do{
        ShowDisplayNew();
        if(c >= 30) { usleep(500000); system("clear"); break; }
        usleep(80000);
        system("clear");
        c++;
    }while(ShiftRightOneBit(NOT_STOP, LOOP_OFF) != 1);

    ClearDisplay();
    /* Показываем курсор */
    system("echo \e[?25h");
}


