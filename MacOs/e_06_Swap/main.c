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
 * исходные данные
 * 0b0000_0111 -> 0x07 стрелка вправо
 * 0b0000_0101 -> 0x05
 * 0b0000_0010 -> 0x02
 * 
 * результат
 * 0b0000_0110 -> 0x06 стрелка вниз 
 * 0b0000_0101 -> 0x05
 * 0b0000_0110 -> 0x06
 */

// void Rotate(unsigned char * array_, int length){

// }

int main(int argc, char* argv[]) {

    system("clear");
    unsigned char array[3] = { 0b00000111, 0b00000101, 0b00000010 };
    unsigned char res[3] = {'\0'};
    ShowData(array, 3);
    int length = 3;

    for(int _i = length - 1; _i >= 0; _i--){
        for(int i = length - 1, x = 0; i >= 0; i--, x++){
            res[_i] |= ((array[x] >> _i ) & 1) << i;
        }
    }

    for(int i = length - 1; i >= 0; i--){
        printf("[%d] - 0x%x\n", i, res[i]);
    }

	return 0;
} 