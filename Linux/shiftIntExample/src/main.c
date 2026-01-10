#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define LEN_BYTE 8

int getByte(int byte, int shift){
    return (byte >> 8 * shift ) & 0xff; 
}

int main(int argc, char* argv[]) {

    int digital = 0x8ff100ff; //0x8ff100ff
    int tmp = 0; 

    printf("0x%x\n", digital);

    for(int x = (int)sizeof(int) - 1; x >= 0; x--){
        tmp = getByte(digital, x);
        for(int i = LEN_BYTE - 1; i >= 0; i--){         
            printf("%d", (tmp >> i) & 0x01);
        }
        printf(" ");
    }
    printf("\n");
    
    return 0;
}
