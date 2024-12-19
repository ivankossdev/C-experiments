#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include "mem.h"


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

void PrintBits(unsigned char * array_, int length){
    for(int i = 0; i < length; i++){
    printf("[%d] 0b", i);
        for(int _i = 7; _i >= 0; _i--){
            printf("%d", (array_[i] >> _i) & 1);
            if(_i == 4) printf("_");
        }
        printf("\n");
    }
    printf("\n");
} 


int main(int argc, char* argv[]) {

    unsigned char array[3] = { 0b00000111, 0b00000101, 0b00000010 };
    unsigned char * rotateArray;
    printf("Original array\n");
    PrintBits(array, 3);

    printf("Rotate array\n");
    rotateArray = Copy(array, 3);
    for(int i = 0; i < 4; i++){
        rotateArray = Rotate(rotateArray, 3);
        PrintBits(rotateArray, 3);
    }
    free(rotateArray);
    
	return 0;
} 
