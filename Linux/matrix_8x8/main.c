#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25
#define FPS 30

const char* palette[256] = {
#define ANSIRGB(R,G,B) "\033[48;2;" #R ";"  #G ";" #B "m "
    ANSIRGB(  0,  0,   0), ANSIRGB(  0,   4,  4), ANSIRGB(  0,  16, 20), ANSIRGB(  0,  28,  36),
    ANSIRGB(  0,  32, 44), ANSIRGB(  0,  36, 48), ANSIRGB( 60,  24, 32), ANSIRGB(100,  16,  16),
    ANSIRGB(132,  12, 12), ANSIRGB(160,   8,  8), ANSIRGB(192,   8,  8), ANSIRGB(220,   4,   4),
    ANSIRGB(252,   0,  0), ANSIRGB(252,   0,  0), ANSIRGB(252,  12,  0), ANSIRGB(252,  28,   0),
    ANSIRGB(252,  40,  0), ANSIRGB(252,  52,  0), ANSIRGB(252,  64,  0), ANSIRGB(252,  80,   0),
    ANSIRGB(252,  92,  0), ANSIRGB(252, 104,  0), ANSIRGB(252, 116,  0), ANSIRGB(252, 132,   0),
    ANSIRGB(252, 144,  0), ANSIRGB(252, 156,  0), ANSIRGB(252, 156,  0), ANSIRGB(252, 160,   0),
    ANSIRGB(252, 160,  0), ANSIRGB(252, 164,  0), ANSIRGB(252, 168,  0), ANSIRGB(252, 168,   0),
    ANSIRGB(252, 172,  0), ANSIRGB(252, 176,  0), ANSIRGB(252, 176,  0), ANSIRGB(252, 180,   0),
    ANSIRGB(252, 180,  0), ANSIRGB(252, 184,  0), ANSIRGB(252, 188,  0), ANSIRGB(252, 188,   0),
    ANSIRGB(252, 192,  0), ANSIRGB(252, 196,  0), ANSIRGB(252, 196,  0), ANSIRGB(252, 200,   0),
    ANSIRGB(252, 204,  0), ANSIRGB(252, 204,  0), ANSIRGB(252, 208,  0), ANSIRGB(252, 212,   0),
    ANSIRGB(252, 212,  0), ANSIRGB(252, 216,  0), ANSIRGB(252, 220,  0), ANSIRGB(252, 220,   0),
    ANSIRGB(252, 224,  0), ANSIRGB(252, 228,  0), ANSIRGB(252, 228,  0), ANSIRGB(252, 232,   0),
    ANSIRGB(252, 232,  0), ANSIRGB(252, 236,  0), ANSIRGB(252, 240,  0), ANSIRGB(252, 240,   0),
    ANSIRGB(252, 244,  0), ANSIRGB(252, 248,  0), ANSIRGB(252, 248,  0), ANSIRGB(252, 252,   0),
#define W ANSIRGB(252,252,252)
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
    W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W
#undef W
#undef ANSIRGB
};

static unsigned char fire[WIDTH * HEIGHT];

int main() {
    printf("\033[2J"); // clear screen
    for (;;) {
        printf("\033[H"); // home

        // rendering body
        {
            fire[rand()%(WIDTH*HEIGHT)] = 255;
        }

        for (int j = 0; j<HEIGHT; j++) {      // show the buffer
            for (int i = 0; i<WIDTH; i++)
                printf("%s", (char *)palette[fire[i+j*WIDTH]]);
            printf("\033[49m\n");
        }
        usleep(1000000/FPS);
    }
    return 0;
}

// #include <stdio.h>
// #include <stdlib.h> 
// #include <unistd.h>
// #include <stdbool.h>
// #include <string.h>
// #include "shape.h"
// #include "font.h"
// #include "display.h"


// unsigned char fig1[8] = {
//     0b00001000,
//     0b00001100,
//     0b01111110,
//     0b01111111,
//     0b01111110,
//     0b00001100,
//     0b00001000,
//     0b00000000
// };

// void PrintFig(unsigned char * fig){
//     for(int i = 0; i < 8; i++)
//         printf("%s\n", CreateString(fig[i]));
//     printf("\n");
// }

// void TestShiftOneShape(void){
//     TCrd crd;
    
//     for(int i = 32; i >= 0; i--){    
//         crd.x = i; crd.y = 0;
//         ShowDisplayAndClear(&crd, fig1, 8);
//         if(i == 16){
//             for(int _i = 0; _i < 8; _i++){
//                 fig1[_i] = ReverseChar(fig1[_i]);
//             }
//         }
//         if(i > 0){
//             usleep(80000);
//             system("clear");
//         }
//     }
// }

// void TestRunString(char str[]){
//     /* Скрываем курсор */
//     system("echo \e[?25l"); 

//     printf("\033[10d \033[10G hello led\n");
//     sleep(2);
//     system("clear");
//     ShiftLongString(str); // "0123456789 .-:"

//     int c = 0;
//     do{
//         ShowDisplayNew();
//         if(c >= 30) { usleep(500000); system("clear"); break; }
//         usleep(80000);
//         system("clear");
//         c++;
//     }while(ShiftRightOneBit(NOT_STOP, LOOP_OFF) != 1);

//     ClearDisplay();
//     TestShiftOneShape();
//     /* Показываем курсор */
//     system("echo \e[?25h");
// }

// int main(int argc, char* argv[]) {
//     system("clear");
//     // TestRunString("0123456789 .-:");
//     for(int i = 0; i < 4; i++){
//         printf("\033[0;%dH%d\n", i * 5, i);
//         usleep(500000);
//     }
    
// 	return 0;
// } 

//    \033[#A передвинуть курсор вверх на # строк
//    \033[#B передвинуть курсор вниз на # строк
//    \033[#С передвинуть курсор вправо на # столбцов
//    \033[#D передвинуть курсор влево на # столбцов
//    \033[#E передвинуть курсор вниз на # строк и поставить в начало строки
//    \033[#F передвинуть курсор вверх на # строк и поставить в начало строки
//    \033[#G переместить курсор в указанный столбец текущей строки
//    \033[#;#H задает абсолютные координаты курсора (строка, столбец)
//    \033]2;BLA_BLA\007   Заголовок окна xterm...