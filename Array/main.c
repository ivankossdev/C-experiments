#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>


char data[];
char *ToUpperString(char *array);
void DualArray(void);

char Array[100][30] = {0};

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
	
	for(x = 0; x < 30; x++){
		for(y = 0; y < 100; y++){
			Array[y][x] = '*';
			printf("%c", Array[y][x]);
		}
		printf("\n");
		Sleep(50);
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
