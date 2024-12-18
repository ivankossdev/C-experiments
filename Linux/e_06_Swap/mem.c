#include "mem.h"

void ShowData(unsigned char * array_, int length){
    for(int i = 0; i < length; i++){
        printf("el[%d] 0x%x\n",i, array_[i]);
    }
    printf("\n");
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