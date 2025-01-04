#include "shape.h"
#include "font.h"

unsigned char * Reverse(unsigned char * _array, int length)
{
	unsigned char * res = calloc((size_t)length, sizeof(unsigned char));

	if(res){
		for(int i = 0, j = length-1; i < j; i++, j--){
			unsigned char tmp = _array[i];
			res[i] = _array[j];
			res[j] = tmp;
		}
	}
	else * res = 0xff;

	return res;
}


unsigned char * Rotate(unsigned char * _array, int length){

    unsigned char * res = calloc((size_t)length, sizeof(unsigned char));

    if (res){
        for(int _i = length - 1; _i >= 0; _i--){
            for(int i = length - 1, x = 0; i >= 0; i--, x++){
                res[_i] |= ((_array[x] >> _i ) & 1) << i;
            }
        }
    }
    return res;
}


unsigned char * Copy(unsigned char * _array, int length ){

    unsigned char * res = calloc((size_t)length, sizeof(unsigned char));

    for(int i = 0; i < length; i++){
        res[i] = _array[i];
    }
    return res;
}


unsigned char * LeftShiftArray(unsigned char * _array, int length){

    unsigned char * arr = calloc((size_t)length, sizeof(unsigned char));

    int count = 0;
    bool state = true;
    unsigned char tmp = 0;
    
    do{
        for(int i = 0; i < length; i++){
            tmp = _array[i] << count;
            if((tmp >> 7) & 0x01 ){
                state = false;
            }
            arr[i] = tmp;
        }
        count++;

        if(count > 7) state = false;
    } while(state);
    return arr;
}


unsigned char * GetSimvolArray(char num){
	unsigned char * simvol = calloc(8, sizeof(unsigned char));

	switch(num){
		case '0': simvol = Copy((unsigned char * )simvol_0, 8); break;
		case '1': simvol = Copy((unsigned char * )simvol_1, 8); break;
		case '2': simvol = Copy((unsigned char * )simvol_2, 8); break;
		case '3': simvol = Copy((unsigned char * )simvol_3, 8); break;
		case '4': simvol = Copy((unsigned char * )simvol_4, 8); break;
		case '5': simvol = Copy((unsigned char * )simvol_5, 8); break;
		case '6': simvol = Copy((unsigned char * )simvol_6, 8); break;
		case '7': simvol = Copy((unsigned char * )simvol_7, 8); break;
		case '8': simvol = Copy((unsigned char * )simvol_8, 8); break;
		case '9': simvol = Copy((unsigned char * )simvol_9, 8); break;
        case 'g': simvol = Copy((unsigned char * )simvol_git, 8); break;
		default: * simvol = 0xff;
	}

    return simvol;
}