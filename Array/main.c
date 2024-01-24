#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>


#define w 100
#define h 25

char data[];
char *ToUpperString(char *array);
void DualArray(void);

char Array[w][h] = {0};

int main(int argc, char** argv) {
	while(1){
		DualArray();
		Sleep(1000);
		system("cls");
	}
	

	return 0;
}

void DualArray(void){
	
	int x = 0, y = 0;
	
	for(x = 0; x < h; x++){
		for(y = 0; y < w; y++){
			/* Строка x == 0 || x == h-1 || y == 0 || y == w-1 задает границы прямоугольника  */
			if(x == 0 || x == h-1 || y == 0 || y == w-1){
				Array[y][x] = '#';
			}
			else{
				Array[y][x] = ' ';
			}
			
			printf("%c", Array[y][x]);
		}
		printf("\n");
//		Sleep(50);
	}
}

char *ToUpperString(char *array){
	int i;
	char *string = &data;
	
	for(i = 0; i < strlen(array); i++){

		if (array[i] != 0x20){
			string[i] = array[i] & ~0x20;
		}
		else{
			string[i] = array[i];
		}
	}
	
	return string;
}
