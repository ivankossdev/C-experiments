#include <string.h>
#include "simvol_handler.h"
#include "draw.h"
#include "font.h"

void AddSimvol(const int *s, int posX, int posY){
	int xCoord, yCoord, _posX, _posY, shift, dataShiftResult, arrayLine;

	posX *= 6;                 // 1 символ = 6 пикселей по X
	_posX = posX + 6;

	posY *= 9;

	if (posY == 0) posY = 1;   // отступ сверху
	if (posY == 18) posY = 17; // отступ снизу

	_posY = posY + 7;

	for(yCoord = posY, shift = 4, arrayLine = 0; yCoord <= _posY; yCoord++, arrayLine++){
		for(xCoord = posX + 2; xCoord <= _posX; xCoord++ ){
			dataShiftResult = (s[arrayLine] >> shift) & 0x01;
			if(dataShiftResult == 1){
				pic[yCoord][xCoord] = '@';
			}
			else{
				pic[yCoord][xCoord] = ' ';
			}
			shift--;
		}
		shift = 4;
	}
}

void SetSimvolPosition(char num, int posX, int posY){

	switch(num){
		case '0':  AddSimvol(simvol_0, posX, posY); break;
		case '1':  AddSimvol(simvol_1, posX, posY); break;
		case '2':  AddSimvol(simvol_2, posX, posY); break;
		case '3':  AddSimvol(simvol_3, posX, posY); break;
		case '4':  AddSimvol(simvol_4, posX, posY); break;
		case '5':  AddSimvol(simvol_5, posX, posY); break;
		case '6':  AddSimvol(simvol_6, posX, posY); break;
		case '7':  AddSimvol(simvol_7, posX, posY); break;
		case '8':  AddSimvol(simvol_8, posX, posY); break;
		case '9':  AddSimvol(simvol_9, posX, posY); break;
		case ':':  AddSimvol(simvol_d_dot, posX, posY); break;
		case '.':  AddSimvol(simvol_dot, posX, posY); break;
		case ' ':  AddSimvol(simvol_space, posX, posY); break;
		case '-':  AddSimvol(simvol_dash, posX, posY); break;
	}
}

void StringBuilder(char *str, int charXPosition, int num_string){
	int str_lenght = strlen(str);
	for(int i = 0; i < str_lenght; i++){
		SetSimvolPosition(str[i], charXPosition, num_string);
		charXPosition++;
	}
}