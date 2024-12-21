#include "shape.h"

void Reverse(unsigned char * array, int countElemnts)
{
    for(int i = 0, j = countElemnts-1; i < j; i++, j--)
    {
        int tmp = array[i];
        array[i] = array[j];
        array[j] = tmp;
    }  
}


unsigned char * Rotate(unsigned char * array_, int length){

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
    char * out = calloc(127, sizeof(unsigned char));

    for(int i = 0; i < length; i++){

        sprintf(buffer, "[%c] 0b", i + '0');
        strncat(out, buffer, lengthBuffer);

        for(int item = 7; item >=0; item--){
            if((*(data + i) >> item) & 1) { sprintf(buffer, "*"); strncat(out, buffer, 1); }
            else { sprintf(buffer, " "); strncat(out, buffer, 1); };
        }

        sprintf(buffer, "\n");
        strncat(out, buffer, 1);
    }
    sprintf(buffer, "\n");
    strncat(out, buffer, 1);
    free(buffer); 
    
    return out;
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