#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>


void Reverse(unsigned char * array, int countElemnts)
{
    for(int i = 0, j = countElemnts-1; i < j; i++, j--)
    {
        int tmp = array[i];
        array[i] = array[j];
        array[j] = tmp;
    }  
}


void ShowData(unsigned char * array_, int length){
    for(int i = 0; i < length; i++){
        printf("el[%d] 0x%x\n",i, array_[i]);
    }
    printf("\n");
}


int LeftShiftArray(unsigned char * array_, int length){

    int count = 0;
    bool state = true;
    unsigned char tmp = 0;
    
    do{
        for(int i = 0; i < length; i++){
            tmp = array_[i] << count;
            if((tmp >> 7) & 0x01 ){
                state = false;
            }
            array_[i] = tmp;
        }
        count++;

        if(count > 7) state = false;
    } while(state);
    return count;
}


void DinMemArray(unsigned char * array_, int length){

    unsigned char * res = malloc(length * sizeof(unsigned char));
    
    if (res){
        for(int i = 0; i < length; i++){
            res[i] = array_[i] + 1;
        }
    }
    for(int i = 0; i < length; i++){
        printf("%x\n", res[i]);
    }
    
    free(res);
}


unsigned char * ResultArray(unsigned char array_[], int length){
    unsigned char * res = calloc(length, sizeof(unsigned char));

    for(int i = 0; i < length; i++){
        res[i] = array_[i] + 2;
    }

    return res;
}


void ShowDataInArray(unsigned char * array_, int length){
    unsigned char * res = ResultArray(array_, 3);
    printf("Dynamic memory allocation\n");
    ShowData(res, 3);
    free(res);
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

/* 
 * исходные данные
 *
 * i = 0
 * [0] 0b0000_0111 -> 0x07 стрелка вправо
 * [1] 0b0000_0101 -> 0x05
 * [2] 0b0000_0010 -> 0x02
 * 
 * i = 1
 * [0] 0b0000_0011 -> 0x03 стрелка вверх 
 * [1] 0b0000_0101 -> 0x05
 * [2] 0b0000_0011 -> 0x03
 * 
 * [0] 0b0000_0110 -> 0x06 стрелка вверх 
 * [1] 0b0000_0101 -> 0x05
 * [2] 0b0000_0110 -> 0x06
 */


unsigned char * Copy(unsigned char * array_, int length ){

    unsigned char * res = calloc(length, sizeof(unsigned char));

    for(int i = 0; i < length; i++){
        res[i] = array_[i];
    }
    return res;
}


int main(int argc, char* argv[]) {

    unsigned char array[3] = { 0b00000111, 0b00000101, 0b00000010 };
    unsigned char * rotateArray;
    
    rotateArray = Copy(array, 3);
    for(int i = 0; i < 4; i++){
        ShowData(rotateArray, 3);
        // if(i == 0) Reverse(rotateArray, 3);
        rotateArray = Rotate(rotateArray, 3);
    }
    free(rotateArray);

	return 0;
} 