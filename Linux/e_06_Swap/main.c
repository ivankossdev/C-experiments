#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>


void Reverse(int * array, int countElemnts)
{
    for(int i = 0, j = countElemnts-1; i < j; i++, j--)
    {
        int tmp = array[i];
        array[i] = array[j];
        array[j] = tmp;
    }  
}

void ShowData(int * array_, int length){
    for(int i = 0; i < length; i++){
        printf("el[%d] 0x%x\n",i, array_[i]);
    }
    printf("\n");
}

int GetShiftValue(int * array_, int length){
    bool on = true;
    length--;
    int element = 0; int nextElement = 0; int shCount = 0;
    int smallCount = 0; int smallValue = 0;

    do{
        smallCount = shCount;
        shCount = 0;
        for(int i = 7; i >= 1; i--){
            element = (array_[length] >> i) & 0x01;
            nextElement = (array_[length] >> i  - 1) & 0x01;
            shCount++;
            if (element < nextElement) break;
        }
        if(smallCount < shCount && smallCount != 0){
            if(smallValue == 0) smallValue = smallCount;
            else if(smallValue > smallCount) smallValue = smallCount;
        }
        length--;
    } while(length >= 0);
    return smallValue;
}

int main(int argc, char* argv[]) {

    int array[6] = { 0b010000001, 0b000000011, 0b00001110, 0b00001110, 0b00000111, 0b00001111 };
    int shift = GetShiftValue(array, 6);

    printf("Shift to %d value\n", shift);
	return 0;
} 