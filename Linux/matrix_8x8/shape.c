#include "shape.h"
#include "font.h"

unsigned char ReverseChar(unsigned char ch){
    unsigned char rv = 0;
    for(int i = 0, t = 7; i < 8; i++, t--){
        rv |= ((ch >> i) & 0x01) << t;
    }
    
    return rv;
}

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


unsigned char * GetLatlArray(char num){
	unsigned char * simvol = calloc(8, sizeof(unsigned char));

	switch(num){
		case '0': simvol = (unsigned char *)simvol_0; break;
		case '1': simvol = (unsigned char *)simvol_1; break;
		case '2': simvol = (unsigned char *)simvol_2; break;
		case '3': simvol = (unsigned char *)simvol_3; break;
		case '4': simvol = (unsigned char *)simvol_4; break;
		case '5': simvol = (unsigned char *)simvol_5; break;
		case '6': simvol = (unsigned char *)simvol_6; break;
		case '7': simvol = (unsigned char *)simvol_7; break;
		case '8': simvol = (unsigned char *)simvol_8; break;
		case '9': simvol = (unsigned char *)simvol_9; break;
        case ' ': simvol = (unsigned char *)simvol_space; break;
        case '.': simvol = (unsigned char *)simvol_dot; break;
        case ':': simvol = (unsigned char *)simvol_d_dot; break;
        case '-': simvol = (unsigned char *)simvol_dash; break;
        case ',': simvol = (unsigned char *)simvol_zap; break;
        case 'A': simvol = (unsigned char *)simvol_A; break;
        case 'B': simvol = (unsigned char *)simvol_B; break;
        case 'C': simvol = (unsigned char *)simvol_C; break;
        case 'D': simvol = (unsigned char *)simvol_D; break;
        case 'E': simvol = (unsigned char *)simvol_E; break;
        case 'F': simvol = (unsigned char *)simvol_F; break;
        case 'G': simvol = (unsigned char *)simvol_G; break;
        case 'H': simvol = (unsigned char *)simvol_H; break;
        case 'I': simvol = (unsigned char *)simvol_I; break;
        case 'J': simvol = (unsigned char *)simvol_J; break;
        case 'K': simvol = (unsigned char *)simvol_K; break;
        case 'L': simvol = (unsigned char *)simvol_L; break;
        case 'M': simvol = (unsigned char *)simvol_M; break;
        case 'N': simvol = (unsigned char *)simvol_N; break;
        case 'O': simvol = (unsigned char *)simvol_O; break;
        case 'P': simvol = (unsigned char *)simvol_P; break;
        case 'R': simvol = (unsigned char *)simvol_R; break;
        case 'S': simvol = (unsigned char *)simvol_S; break;
        case 'T': simvol = (unsigned char *)simvol_T; break;
        case 'U': simvol = (unsigned char *)simvol_U; break;
        case 'V': simvol = (unsigned char *)simvol_V; break;
        case 'W': simvol = (unsigned char *)simvol_W; break;
        case 'Q': simvol = (unsigned char *)simvol_Q; break;
        case 'X': simvol = (unsigned char *)simvol_X; break;
        case 'Y': simvol = (unsigned char *)simvol_Y; break;
        case 'Z': simvol = (unsigned char *)simvol_Z; break;
        case 'a': simvol = (unsigned char *)simvol_a; break;
        case 'b': simvol = (unsigned char *)simvol_b; break;
        case 'c': simvol = (unsigned char *)simvol_c; break;
        case 'd': simvol = (unsigned char *)simvol_d; break;
        case 'e': simvol = (unsigned char *)simvol_e; break;
        case 'f': simvol = (unsigned char *)simvol_f; break;
        case 'g': simvol = (unsigned char *)simvol_g; break;
        case 'h': simvol = (unsigned char *)simvol_h; break;
        case 'i': simvol = (unsigned char *)simvol_i; break;
        case 'j': simvol = (unsigned char *)simvol_j; break;
        case 'k': simvol = (unsigned char *)simvol_k; break;
        case 'l': simvol = (unsigned char *)simvol_l; break;
        case 'm': simvol = (unsigned char *)simvol_m; break;
        case 'n': simvol = (unsigned char *)simvol_n; break;
        case 'o': simvol = (unsigned char *)simvol_o; break;
        case 'p': simvol = (unsigned char *)simvol_p; break;
        case 'r': simvol = (unsigned char *)simvol_r; break;
        case 's': simvol = (unsigned char *)simvol_s; break;
        case 't': simvol = (unsigned char *)simvol_t; break;
        case 'u': simvol = (unsigned char *)simvol_u; break;
        case 'v': simvol = (unsigned char *)simvol_v; break;
        case 'w': simvol = (unsigned char *)simvol_w; break;
        case 'q': simvol = (unsigned char *)simvol_q; break;
        case 'x': simvol = (unsigned char *)simvol_x; break;
        case 'y': simvol = (unsigned char *)simvol_y; break;
        case 'z': simvol = (unsigned char *)simvol_z; break;
        case '!': simvol = (unsigned char *)simvol_0x21; break;
        case '\"': simvol = (unsigned char *)simvol_0x22; break;
        case '#': simvol = (unsigned char *)simvol_0x23; break;
		default: * simvol = 0x1f;
	}

    return simvol;
}

unsigned char * GetCyrilicArray(int ch){
	unsigned char * simvol = calloc(8, sizeof(unsigned char));

	switch(ch){
        case 0xd090: simvol = (unsigned char *)cyr_d090; break; // А
        case 0xd091: simvol = (unsigned char *)cyr_d091; break; // Б
        case 0xd092: simvol = (unsigned char *)cyr_d092; break; // В
        case 0xd093: simvol = (unsigned char *)cyr_d093; break; // Г
        case 0xd094: simvol = (unsigned char *)cyr_d094; break; // Д
        case 0xd095: simvol = (unsigned char *)cyr_d095; break; // Е
        case 0xd096: simvol = (unsigned char *)cyr_d096; break; // Ж
        case 0xd097: simvol = (unsigned char *)cyr_d097; break; // З
        case 0xd098: simvol = (unsigned char *)cyr_d098; break; // И
        case 0xd099: simvol = (unsigned char *)cyr_d099; break; // Й
        case 0xd09a: simvol = (unsigned char *)cyr_d09a; break; // К
        case 0xd09b: simvol = (unsigned char *)cyr_d09b; break; // Л
        case 0xd09c: simvol = (unsigned char *)cyr_d09c; break; // М
        case 0xd09d: simvol = (unsigned char *)cyr_d09d; break; // Н
        case 0xd09e: simvol = (unsigned char *)cyr_d09e; break; // О
        case 0xd09f: simvol = (unsigned char *)cyr_d09f; break; // П
        case 0xd0a0: simvol = (unsigned char *)cyr_d0a0; break; // Р
        case 0xd0a1: simvol = (unsigned char *)cyr_d0a1; break; // С
        case 0xd0a2: simvol = (unsigned char *)cyr_d0a2; break; // Т
        case 0xd0a3: simvol = (unsigned char *)cyr_d0a3; break; // У
        case 0xd0a4: simvol = (unsigned char *)cyr_d0a4; break; // Ф
        case 0xd0a5: simvol = (unsigned char *)cyr_d0a5; break; // Х
        case 0xd0a6: simvol = (unsigned char *)cyr_d0a6; break; // Ц
        case 0xd0a7: simvol = (unsigned char *)cyr_d0a7; break; // Ч
        case 0xd0a8: simvol = (unsigned char *)cyr_d0a8; break; // Ш
        case 0xd0a9: simvol = (unsigned char *)cyr_d0a9; break; // Щ
        case 0xd0aa: simvol = (unsigned char *)cyr_d0aa; break; // Ъ
        case 0xd0ab: simvol = (unsigned char *)cyr_d0ab; break; // Ы
        case 0xd0ac: simvol = (unsigned char *)cyr_d0ac; break; // Ь
        case 0xd0ad: simvol = (unsigned char *)cyr_d0ad; break; // Э
        case 0xd0ae: simvol = (unsigned char *)cyr_d0ae; break; // Ю
        case 0xd0af: simvol = (unsigned char *)cyr_d0af; break; // Я
        case 0xd0b0: simvol = (unsigned char *)cyr_d0b0; break; // а
        case 0xd0b1: simvol = (unsigned char *)cyr_d0b1; break; // б
        case 0xd0b2: simvol = (unsigned char *)cyr_d0b2; break; // в
        case 0xd0b3: simvol = (unsigned char *)cyr_d0b3; break; // г
        case 0xd0b4: simvol = (unsigned char *)cyr_d0b4; break; // д
        case 0xd0b5: simvol = (unsigned char *)cyr_d0b5; break; // е
        case 0xd0b6: simvol = (unsigned char *)cyr_d0b6; break; // ж
        case 0xd0b7: simvol = (unsigned char *)cyr_d0b7; break; // з
        case 0xd0b8: simvol = (unsigned char *)cyr_d0b8; break; // и
        case 0xd0b9: simvol = (unsigned char *)cyr_d0b9; break; // й
        case 0xd0ba: simvol = (unsigned char *)cyr_d0ba; break; // к
        case 0xd0bb: simvol = (unsigned char *)cyr_d0bb; break; // л
        case 0xd0bc: simvol = (unsigned char *)cyr_d0bc; break; // м
        case 0xd0bd: simvol = (unsigned char *)cyr_d0bd; break; // н
        case 0xd0be: simvol = (unsigned char *)cyr_d0be; break; // о
        case 0xd0bf: simvol = (unsigned char *)cyr_d0bf; break; // п
        case 0xd180: simvol = (unsigned char *)cyr_d180; break; // р
        case 0xd181: simvol = (unsigned char *)cyr_d181; break; // с
        case 0xd182: simvol = (unsigned char *)cyr_d182; break; // т
        case 0xd183: simvol = (unsigned char *)cyr_d183; break; // у
        case 0xd184: simvol = (unsigned char *)cyr_d184; break; // ф
        case 0xd185: simvol = (unsigned char *)cyr_d185; break; // х
        case 0xd186: simvol = (unsigned char *)cyr_d186; break; // ц
        case 0xd187: simvol = (unsigned char *)cyr_d187; break; // ч
        case 0xd188: simvol = (unsigned char *)cyr_d188; break; // ш
        case 0xd189: simvol = (unsigned char *)cyr_d189; break; // щ
        case 0xd18a: simvol = (unsigned char *)cyr_d18a; break; // ъ
        case 0xd18b: simvol = (unsigned char *)cyr_d18b; break; // ы
        case 0xd18c: simvol = (unsigned char *)cyr_d18c; break; // ь
        case 0xd18d: simvol = (unsigned char *)cyr_d18d; break; // э
        case 0xd18e: simvol = (unsigned char *)cyr_d18e; break; // ю
        case 0xd18f: simvol = (unsigned char *)cyr_d18f; break; // я

        default: * simvol = 0b10001011;
	}

    return simvol;
}