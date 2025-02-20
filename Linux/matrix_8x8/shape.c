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
	unsigned char * s = calloc(8, sizeof(unsigned char));

	switch(num){
		case '0': s = (unsigned char *)s_0; break;
		case '1': s = (unsigned char *)s_1; break;
		case '2': s = (unsigned char *)s_2; break;
		case '3': s = (unsigned char *)s_3; break;
		case '4': s = (unsigned char *)s_4; break;
		case '5': s = (unsigned char *)s_5; break;
		case '6': s = (unsigned char *)s_6; break;
		case '7': s = (unsigned char *)s_7; break;
		case '8': s = (unsigned char *)s_8; break;
		case '9': s = (unsigned char *)s_9; break;
        case 'A': s = (unsigned char *)s_A; break;
        case 'B': s = (unsigned char *)s_B; break;
        case 'C': s = (unsigned char *)s_C; break;
        case 'D': s = (unsigned char *)s_D; break;
        case 'E': s = (unsigned char *)s_E; break;
        case 'F': s = (unsigned char *)s_F; break;
        case 'G': s = (unsigned char *)s_G; break;
        case 'H': s = (unsigned char *)s_H; break;
        case 'I': s = (unsigned char *)s_I; break;
        case 'J': s = (unsigned char *)s_J; break;
        case 'K': s = (unsigned char *)s_K; break;
        case 'L': s = (unsigned char *)s_L; break;
        case 'M': s = (unsigned char *)s_M; break;
        case 'N': s = (unsigned char *)s_N; break;
        case 'O': s = (unsigned char *)s_O; break;
        case 'P': s = (unsigned char *)s_P; break;
        case 'R': s = (unsigned char *)s_R; break;
        case 'S': s = (unsigned char *)s_S; break;
        case 'T': s = (unsigned char *)s_T; break;
        case 'U': s = (unsigned char *)s_U; break;
        case 'V': s = (unsigned char *)s_V; break;
        case 'W': s = (unsigned char *)s_W; break;
        case 'Q': s = (unsigned char *)s_Q; break;
        case 'X': s = (unsigned char *)s_X; break;
        case 'Y': s = (unsigned char *)s_Y; break;
        case 'Z': s = (unsigned char *)s_Z; break;
        case 'a': s = (unsigned char *)s_a; break;
        case 'b': s = (unsigned char *)s_b; break;
        case 'c': s = (unsigned char *)s_c; break;
        case 'd': s = (unsigned char *)s_d; break;
        case 'e': s = (unsigned char *)s_e; break;
        case 'f': s = (unsigned char *)s_f; break;
        case 'g': s = (unsigned char *)s_g; break;
        case 'h': s = (unsigned char *)s_h; break;
        case 'i': s = (unsigned char *)s_i; break;
        case 'j': s = (unsigned char *)s_j; break;
        case 'k': s = (unsigned char *)s_k; break;
        case 'l': s = (unsigned char *)s_l; break;
        case 'm': s = (unsigned char *)s_m; break;
        case 'n': s = (unsigned char *)s_n; break;
        case 'o': s = (unsigned char *)s_o; break;
        case 'p': s = (unsigned char *)s_p; break;
        case 'r': s = (unsigned char *)s_r; break;
        case 's': s = (unsigned char *)s_s; break;
        case 't': s = (unsigned char *)s_t; break;
        case 'u': s = (unsigned char *)s_u; break;
        case 'v': s = (unsigned char *)s_v; break;
        case 'w': s = (unsigned char *)s_w; break;
        case 'q': s = (unsigned char *)s_q; break;
        case 'x': s = (unsigned char *)s_x; break;
        case 'y': s = (unsigned char *)s_y; break;
        case 'z': s = (unsigned char *)s_z; break;
        case ' ': s = (unsigned char *)s_0x20; break;
        case '!': s = (unsigned char *)s_0x21; break;
        case '\"': s = (unsigned char *)s_0x22; break;
        case '#': s = (unsigned char *)s_0x23; break;
        case '$': s = (unsigned char *)s_0x24; break;
        case '%': s = (unsigned char *)s_0x25; break;
        case '*': s = (unsigned char *)s_0x2a; break;
        case ',': s = (unsigned char *)s_0x2c; break;
        case '-': s = (unsigned char *)s_0x2d; break;
        case '.': s = (unsigned char *)s_0x2e; break;
        case ':': s = (unsigned char *)s_0x3a; break;
		default: * s = 0x1f;
	}

    return s;
}

unsigned char * GetCyrilicArray(int ch){
	unsigned char * s = calloc(8, sizeof(unsigned char));

	switch(ch){
        case 0xd090: s = (unsigned char *)cyr_d090; break; // А
        case 0xd091: s = (unsigned char *)cyr_d091; break; // Б
        case 0xd092: s = (unsigned char *)cyr_d092; break; // В
        case 0xd093: s = (unsigned char *)cyr_d093; break; // Г
        case 0xd094: s = (unsigned char *)cyr_d094; break; // Д
        case 0xd095: s = (unsigned char *)cyr_d095; break; // Е
        case 0xd096: s = (unsigned char *)cyr_d096; break; // Ж
        case 0xd097: s = (unsigned char *)cyr_d097; break; // З
        case 0xd098: s = (unsigned char *)cyr_d098; break; // И
        case 0xd099: s = (unsigned char *)cyr_d099; break; // Й
        case 0xd09a: s = (unsigned char *)cyr_d09a; break; // К
        case 0xd09b: s = (unsigned char *)cyr_d09b; break; // Л
        case 0xd09c: s = (unsigned char *)cyr_d09c; break; // М
        case 0xd09d: s = (unsigned char *)cyr_d09d; break; // Н
        case 0xd09e: s = (unsigned char *)cyr_d09e; break; // О
        case 0xd09f: s = (unsigned char *)cyr_d09f; break; // П
        case 0xd0a0: s = (unsigned char *)cyr_d0a0; break; // Р
        case 0xd0a1: s = (unsigned char *)cyr_d0a1; break; // С
        case 0xd0a2: s = (unsigned char *)cyr_d0a2; break; // Т
        case 0xd0a3: s = (unsigned char *)cyr_d0a3; break; // У
        case 0xd0a4: s = (unsigned char *)cyr_d0a4; break; // Ф
        case 0xd0a5: s = (unsigned char *)cyr_d0a5; break; // Х
        case 0xd0a6: s = (unsigned char *)cyr_d0a6; break; // Ц
        case 0xd0a7: s = (unsigned char *)cyr_d0a7; break; // Ч
        case 0xd0a8: s = (unsigned char *)cyr_d0a8; break; // Ш
        case 0xd0a9: s = (unsigned char *)cyr_d0a9; break; // Щ
        case 0xd0aa: s = (unsigned char *)cyr_d0aa; break; // Ъ
        case 0xd0ab: s = (unsigned char *)cyr_d0ab; break; // Ы
        case 0xd0ac: s = (unsigned char *)cyr_d0ac; break; // Ь
        case 0xd0ad: s = (unsigned char *)cyr_d0ad; break; // Э
        case 0xd0ae: s = (unsigned char *)cyr_d0ae; break; // Ю
        case 0xd0af: s = (unsigned char *)cyr_d0af; break; // Я
        case 0xd0b0: s = (unsigned char *)cyr_d0b0; break; // а
        case 0xd0b1: s = (unsigned char *)cyr_d0b1; break; // б
        case 0xd0b2: s = (unsigned char *)cyr_d0b2; break; // в
        case 0xd0b3: s = (unsigned char *)cyr_d0b3; break; // г
        case 0xd0b4: s = (unsigned char *)cyr_d0b4; break; // д
        case 0xd0b5: s = (unsigned char *)cyr_d0b5; break; // е
        case 0xd0b6: s = (unsigned char *)cyr_d0b6; break; // ж
        case 0xd0b7: s = (unsigned char *)cyr_d0b7; break; // з
        case 0xd0b8: s = (unsigned char *)cyr_d0b8; break; // и
        case 0xd0b9: s = (unsigned char *)cyr_d0b9; break; // й
        case 0xd0ba: s = (unsigned char *)cyr_d0ba; break; // к
        case 0xd0bb: s = (unsigned char *)cyr_d0bb; break; // л
        case 0xd0bc: s = (unsigned char *)cyr_d0bc; break; // м
        case 0xd0bd: s = (unsigned char *)cyr_d0bd; break; // н
        case 0xd0be: s = (unsigned char *)cyr_d0be; break; // о
        case 0xd0bf: s = (unsigned char *)cyr_d0bf; break; // п
        case 0xd180: s = (unsigned char *)cyr_d180; break; // р
        case 0xd181: s = (unsigned char *)cyr_d181; break; // с
        case 0xd182: s = (unsigned char *)cyr_d182; break; // т
        case 0xd183: s = (unsigned char *)cyr_d183; break; // у
        case 0xd184: s = (unsigned char *)cyr_d184; break; // ф
        case 0xd185: s = (unsigned char *)cyr_d185; break; // х
        case 0xd186: s = (unsigned char *)cyr_d186; break; // ц
        case 0xd187: s = (unsigned char *)cyr_d187; break; // ч
        case 0xd188: s = (unsigned char *)cyr_d188; break; // ш
        case 0xd189: s = (unsigned char *)cyr_d189; break; // щ
        case 0xd18a: s = (unsigned char *)cyr_d18a; break; // ъ
        case 0xd18b: s = (unsigned char *)cyr_d18b; break; // ы
        case 0xd18c: s = (unsigned char *)cyr_d18c; break; // ь
        case 0xd18d: s = (unsigned char *)cyr_d18d; break; // э
        case 0xd18e: s = (unsigned char *)cyr_d18e; break; // ю
        case 0xd18f: s = (unsigned char *)cyr_d18f; break; // я

        default: * s = 0b10001011;
	}

    return s;
}