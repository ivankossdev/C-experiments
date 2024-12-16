#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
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

/*
 * 0b0000_0110 -> 0x06 стрелка вниз 
 * 0b0000_0101 -> 0x05
 * 0b0000_0110 -> 0x06
 * 
 * 0b0000_0111 -> 0x07 стрелка вправо
 * 0b0000_0101 -> 0x05
 * 0b0000_0010 -> 0x02
 */

// void Rotate(unsigned char * array_, int length){

// }

int main(int argc, char* argv[]) {

    system("clear");
    unsigned char array[3] = { 0b00000111, 0b00000101, 0b00000010 };
    unsigned char res[3] = {'\0'};
    ShowData(array, 3);
    int length = 3;
    int _i = length - 1;

    //2
    for(int i = length - 1, x = 0; i >= 0; i--, x++){
        res[_i] |= ((array[x] >> _i ) & 1) << i;
    }
    _i--;
    // res[2] |= ((array[0] >> 2 ) & 1) << 2;
    // res[2] |= ((array[1] >> 2 ) & 1) << 1;
    // res[2] |= ((array[2] >> 2 ) & 1) << 0;

    //1
    for(int i = length - 1, x = 0; i >= 0; i--, x++){
        res[_i] |= ((array[x] >> _i ) & 1) << i;
    }
    // res[1] |= ((array[0] >> 1 ) & 1) << 2;
    // res[1] |= ((array[1] >> 1 ) & 1) << 1;
    // res[1] |= ((array[2] >> 1 ) & 1) << 0;
    _i--;
    // 0
    for(int i = length - 1, x = 0; i >= 0; i--, x++){
        res[_i] |= ((array[x] >> _i ) & 1) << i;
    }
    // res[0] |= ((array[0] >> 0 ) & 1) << 2;
    // res[0] |= ((array[1] >> 0 ) & 1) << 1;
    // res[0] |= ((array[2] >> 0 ) & 1) << 0;

    for(int i = length - 1; i >= 0; i--){
        printf("[%d] - 0x%x\n",i, res[i]);
    }

	return 0;
} 