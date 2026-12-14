#include "shape.h"
#include "font.h"

unsigned char ReverseChar(unsigned char ch){
    unsigned char rv = 0;
    for(int i = 0, t = 7; i < 8; i++, t--){
        rv |= ((ch >> i) & 0x01) << t;
    }
    
    return rv;
}

unsigned char * Reverse(const unsigned char * _array, int length)
{
	if(!_array || length <= 0) return NULL;

	unsigned char * res = malloc((size_t)length);
	if(!res) return NULL;

	/* Копируем с конца: так корректно обрабатывается и нечётная длина. */
	for(int i = 0; i < length; i++){
		res[i] = _array[length - 1 - i];
	}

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
    switch(num){
        case '0': return (unsigned char *)s_0;
        case '1': return (unsigned char *)s_1;
        case '2': return (unsigned char *)s_2;
        case '3': return (unsigned char *)s_3;
        case '4': return (unsigned char *)s_4;
        case '5': return (unsigned char *)s_5;
        case '6': return (unsigned char *)s_6;
        case '7': return (unsigned char *)s_7;
        case '8': return (unsigned char *)s_8;
        case '9': return (unsigned char *)s_9;
        case 'A': return (unsigned char *)s_A;
        case 'B': return (unsigned char *)s_B;
        case 'C': return (unsigned char *)s_C;
        case 'D': return (unsigned char *)s_D;
        case 'E': return (unsigned char *)s_E;
        case 'F': return (unsigned char *)s_F;
        case 'G': return (unsigned char *)s_G;
        case 'H': return (unsigned char *)s_H;
        case 'I': return (unsigned char *)s_I;
        case 'J': return (unsigned char *)s_J;
        case 'K': return (unsigned char *)s_K;
        case 'L': return (unsigned char *)s_L;
        case 'M': return (unsigned char *)s_M;
        case 'N': return (unsigned char *)s_N;
        case 'O': return (unsigned char *)s_O;
        case 'P': return (unsigned char *)s_P;
        case 'R': return (unsigned char *)s_R;
        case 'S': return (unsigned char *)s_S;
        case 'T': return (unsigned char *)s_T;
        case 'U': return (unsigned char *)s_U;
        case 'V': return (unsigned char *)s_V;
        case 'W': return (unsigned char *)s_W;
        case 'Q': return (unsigned char *)s_Q;
        case 'X': return (unsigned char *)s_X;
        case 'Y': return (unsigned char *)s_Y;
        case 'Z': return (unsigned char *)s_Z;
        case 'a': return (unsigned char *)s_a;
        case 'b': return (unsigned char *)s_b;
        case 'c': return (unsigned char *)s_c;
        case 'd': return (unsigned char *)s_d;
        case 'e': return (unsigned char *)s_e;
        case 'f': return (unsigned char *)s_f;
        case 'g': return (unsigned char *)s_g;
        case 'h': return (unsigned char *)s_h;
        case 'i': return (unsigned char *)s_i;
        case 'j': return (unsigned char *)s_j;
        case 'k': return (unsigned char *)s_k;
        case 'l': return (unsigned char *)s_l;
        case 'm': return (unsigned char *)s_m;
        case 'n': return (unsigned char *)s_n;
        case 'o': return (unsigned char *)s_o;
        case 'p': return (unsigned char *)s_p;
        case 'r': return (unsigned char *)s_r;
        case 's': return (unsigned char *)s_s;
        case 't': return (unsigned char *)s_t;
        case 'u': return (unsigned char *)s_u;
        case 'v': return (unsigned char *)s_v;
        case 'w': return (unsigned char *)s_w;
        case 'q': return (unsigned char *)s_q;
        case 'x': return (unsigned char *)s_x;
        case 'y': return (unsigned char *)s_y;
        case 'z': return (unsigned char *)s_z;
        case ' ': return (unsigned char *)s_0x20;
        case '!': return (unsigned char *)s_0x21;
        case '\"': return (unsigned char *)s_0x22;
        case '#': return (unsigned char *)s_0x23;
        case '$': return (unsigned char *)s_0x24;
        case '%': return (unsigned char *)s_0x25;
        case '&': return (unsigned char *)s_0x26;
        case '\'': return (unsigned char *)s_0x27;
        case '(': return (unsigned char *)s_0x28;
        case ')': return (unsigned char *)s_0x29;
        case '*': return (unsigned char *)s_0x2a;
        case '+': return (unsigned char *)s_0x2b;
        case ',': return (unsigned char *)s_0x2c;
        case '-': return (unsigned char *)s_0x2d;
        case '.': return (unsigned char *)s_0x2e;
        case '/': return (unsigned char *)s_0x2f;
        case ':': return (unsigned char *)s_0x3a;
        case ';': return (unsigned char *)s_0x3b;
        case '<': return (unsigned char *)s_0x3c;
        case '=': return (unsigned char *)s_0x3d;
        case '>': return (unsigned char *)s_0x3e;
        case '?': return (unsigned char *)s_0x3f;
        case '@': return (unsigned char *)s_0x40;
        case '\\': return (unsigned char *)s_0x5c;
        case '^': return (unsigned char *)s_0x5e;
        case '|': return (unsigned char *)s_0x7c;
        default: return (unsigned char *)s_0x20; // пробел как запасной
    }
}


unsigned char * GetCyrilicArray(int ch){

	switch(ch){
        case 0xd081: return (unsigned char *)cyr_d095;  // Ё (пока без точек, как Е)
        case 0xd191: return (unsigned char *)cyr_d0b5;  // ё (пока без точек, как е)
        case 0xd090: return (unsigned char *)cyr_d090;  // А
        case 0xd091: return (unsigned char *)cyr_d091;  // Б
        case 0xd092: return (unsigned char *)cyr_d092;  // В
        case 0xd093: return (unsigned char *)cyr_d093;  // Г
        case 0xd094: return (unsigned char *)cyr_d094;  // Д
        case 0xd095: return (unsigned char *)cyr_d095;  // Е
        case 0xd096: return (unsigned char *)cyr_d096;  // Ж
        case 0xd097: return (unsigned char *)cyr_d097;  // З
        case 0xd098: return (unsigned char *)cyr_d098;  // И
        case 0xd099: return (unsigned char *)cyr_d099;  // Й
        case 0xd09a: return (unsigned char *)cyr_d09a;  // К
        case 0xd09b: return (unsigned char *)cyr_d09b;  // Л
        case 0xd09c: return (unsigned char *)cyr_d09c;  // М
        case 0xd09d: return (unsigned char *)cyr_d09d;  // Н
        case 0xd09e: return (unsigned char *)cyr_d09e;  // О
        case 0xd09f: return (unsigned char *)cyr_d09f;  // П
        case 0xd0a0: return (unsigned char *)cyr_d0a0;  // Р
        case 0xd0a1: return (unsigned char *)cyr_d0a1;  // С
        case 0xd0a2: return (unsigned char *)cyr_d0a2;  // Т
        case 0xd0a3: return (unsigned char *)cyr_d0a3;  // У
        case 0xd0a4: return (unsigned char *)cyr_d0a4;  // Ф
        case 0xd0a5: return (unsigned char *)cyr_d0a5;  // Х
        case 0xd0a6: return (unsigned char *)cyr_d0a6;  // Ц
        case 0xd0a7: return (unsigned char *)cyr_d0a7;  // Ч
        case 0xd0a8: return (unsigned char *)cyr_d0a8;  // Ш
        case 0xd0a9: return (unsigned char *)cyr_d0a9;  // Щ
        case 0xd0aa: return (unsigned char *)cyr_d0aa;  // Ъ
        case 0xd0ab: return (unsigned char *)cyr_d0ab;  // Ы
        case 0xd0ac: return (unsigned char *)cyr_d0ac;  // Ь
        case 0xd0ad: return (unsigned char *)cyr_d0ad;  // Э
        case 0xd0ae: return (unsigned char *)cyr_d0ae;  // Ю
        case 0xd0af: return (unsigned char *)cyr_d0af;  // Я
        case 0xd0b0: return (unsigned char *)cyr_d0b0;  // а
        case 0xd0b1: return (unsigned char *)cyr_d0b1;  // б
        case 0xd0b2: return (unsigned char *)cyr_d0b2;  // в
        case 0xd0b3: return (unsigned char *)cyr_d0b3;  // г
        case 0xd0b4: return (unsigned char *)cyr_d0b4;  // д
        case 0xd0b5: return (unsigned char *)cyr_d0b5;  // е
        case 0xd0b6: return (unsigned char *)cyr_d0b6;  // ж
        case 0xd0b7: return (unsigned char *)cyr_d0b7;  // з
        case 0xd0b8: return (unsigned char *)cyr_d0b8;  // и
        case 0xd0b9: return (unsigned char *)cyr_d0b9;  // й
        case 0xd0ba: return (unsigned char *)cyr_d0ba;  // к
        case 0xd0bb: return (unsigned char *)cyr_d0bb;  // л
        case 0xd0bc: return (unsigned char *)cyr_d0bc;  // м
        case 0xd0bd: return (unsigned char *)cyr_d0bd;  // н
        case 0xd0be: return (unsigned char *)cyr_d0be;  // о
        case 0xd0bf: return (unsigned char *)cyr_d0bf;  // п
        case 0xd180: return (unsigned char *)cyr_d180;  // р
        case 0xd181: return (unsigned char *)cyr_d181;  // с
        case 0xd182: return (unsigned char *)cyr_d182;  // т
        case 0xd183: return (unsigned char *)cyr_d183;  // у
        case 0xd184: return (unsigned char *)cyr_d184;  // ф
        case 0xd185: return (unsigned char *)cyr_d185;  // х
        case 0xd186: return (unsigned char *)cyr_d186;  // ц
        case 0xd187: return (unsigned char *)cyr_d187;  // ч
        case 0xd188: return (unsigned char *)cyr_d188;  // ш
        case 0xd189: return (unsigned char *)cyr_d189;  // щ
        case 0xd18a: return (unsigned char *)cyr_d18a;  // ъ
        case 0xd18b: return (unsigned char *)cyr_d18b;  // ы
        case 0xd18c: return (unsigned char *)cyr_d18c;  // ь
        case 0xd18d: return (unsigned char *)cyr_d18d;  // э
        case 0xd18e: return (unsigned char *)cyr_d18e;  // ю
        case 0xd18f: return (unsigned char *)cyr_d18f;  // я
        default: return (unsigned char *)s_0x20; // неизвестный символ — пробел
	}
}