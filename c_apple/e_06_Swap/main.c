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

    unsigned char array[3] = { 0b01001111, 0b00001111, 0b00001111 };

    ShowData(array, 3);
    int stp = LeftShiftArray(array, 3);
    ShowData(array, 3);

    Reverse(array, 3);
    LeftShiftArray(array, 3);
    ShowData(array, 3);

	return 0;
} 