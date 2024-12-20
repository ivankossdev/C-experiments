#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include "mem.h"

void Reverse(unsigned char * array, int countElemnts);
void * Rotate(unsigned char * array_, int length);
unsigned char * Copy(unsigned char * array_, int length);
char * PrintBits(unsigned char * data, int length);

int main(int argc, char* argv[]) {
    unsigned char array[8] = { 0b00011111, 0b00001110, 0b00000100, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000 };
    char * str;

    unsigned char * rotateArray;
    printf("Original array\n\n");
    str = PrintBits(array, 8);
    printf("%s", str);

    printf("Rotate array\n\n");
    rotateArray = Copy(array, 8);

    for(int i = 0; i < 4; i++){
        rotateArray = Rotate(rotateArray, 8);
        str = PrintBits(rotateArray, 8);
        printf("%s", str);
    }

    free(rotateArray); free(str);

	return 0;
} 

void Reverse(unsigned char * array, int countElemnts)
{
    for(int i = 0, j = countElemnts-1; i < j; i++, j--)
    {
        int tmp = array[i];
        array[i] = array[j];
        array[j] = tmp;
    }  
}


void * Rotate(unsigned char * array_, int length){

    unsigned char * res = calloc(length, sizeof(unsigned char));

    if (res){
        for(int _i = length - 1; _i >= 0; _i--){
            for(int i = length - 1, x = 0; i >= 0; i--, x++){
                res[_i] |= ((array_[x] >> _i ) & 1) << i;
            }
        }
    }
    return res;
}

unsigned char * Copy(unsigned char * array_, int length ){

    unsigned char * res = calloc(length, sizeof(unsigned char));

    for(int i = 0; i < length; i++){
        res[i] = array_[i];
    }
    return res;
}

char * PrintBits(unsigned char * data, int length){
    int lengthBuffer = (int)strlen("[ ] 0b") + 1;

    char * buffer = calloc(lengthBuffer, sizeof(unsigned char));
    char * out = calloc(1024, sizeof(unsigned char));

    for(int i = 0; i < length; i++){
        sprintf(buffer, "[%c] 0b", i + '0');
        strncat(out, buffer, lengthBuffer);
        for(int item = 7; item >=0; item--){
            if((*(data + i) >> item) & 1) { sprintf(buffer, "1"); strncat(out, buffer, 1); }
            else { sprintf(buffer, "0"); strncat(out, buffer, 1); };
        }
        sprintf(buffer, "\n");
        strncat(out, buffer, 1);
    }
    sprintf(buffer, "\n");
    strncat(out, buffer, 1);
    free(buffer); 
    return out;
}