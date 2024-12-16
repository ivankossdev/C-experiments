#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include "simvol_handler.h"
#include "draw.h"
#include "font.h"

void AddSimvol(const int *s, int posX, int posY){
	int xCoord, yCoord, _posX, _posY, shift, dataShiftResult, arrayLine;
	
	posX *= 6;                 // ������������� ������ �� ��������� �
	_posX = posX + 6; 
	
	posY *= 9;

	if (posY == 0) posY = 1;   // ������ ������
	if (posY == 18) posY = 17; // ������ ������ 

	_posY = posY + 7;
	
	for(yCoord = posY, shift = 4, arrayLine = 0; yCoord <= _posY; yCoord++, arrayLine++){
	//	printf("posY = %d _posY = %d \n", posY, _posY);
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

void TestSimvol(int *s){
	int i, _i, d;
	
	for(i = 0; i < 8; i++){
		for(_i = 6; _i >= 0; _i--){
			d = (s[i] >> _i) & 0x1;
			if (d) printf("@");
			else printf(" ");
		}
		printf("\n");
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
		SetSimvolPosition(str[i], charXPosition, num_string	);
		charXPosition++;
	}
}

void PrintStringOneBySimvol(char* string, bool freeze, TCharPosition* pos) {
	pos->column = 0;
	pos->row = 0;
	pos->count = 0;
	pos->setZeroCnt = false;

	int lenght = strlen(string);

	for (pos->count = 0; pos->count < lenght; pos->count++) {

		if (pos->count < 15) {
			pos->row = 0;
			pos->column = pos->count;
		}
		else if ((pos->count >= 15 && pos->count < 30) && pos->setZeroCnt == false) {
			pos->row = 1;
			pos->setZeroCnt = true;
			pos->column = 0;
		}
		else if ((pos->count >= 15 && pos->count < 30) && pos->setZeroCnt != false) {
			pos->column += 1;
		}

		else if ((pos->count >= 30 && pos->count <= MAX_SIMVOL) && pos->setZeroCnt != false) {
			pos->row = 2;
			pos->setZeroCnt = false;
			pos->column = 0;
		}
		else if ((pos->count >= 30 && pos->count <= MAX_SIMVOL) && pos->setZeroCnt == false) {
			pos->column += 1;
		}

		if (pos->count > MAX_SIMVOL) break;

		SetSimvolPosition(string[pos->count], pos->column, pos->row);
		DrawObj();
		if(freeze) usleep(50000);

		if (pos->count < lenght - 1)
			system("clear");
	}
}

void AddStringTopic(char * string, int posX){
	for(int i = 0; i < strlen(string); i++){
		pic[24][i + posX] = string[i];
	}
}
