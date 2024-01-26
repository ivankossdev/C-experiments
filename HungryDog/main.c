#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

int main(int argc, char *argv[]) {
	char mas[10][21] = {0};
	int i;
	//Координаты собаки
	int x = 10, y = 5;
	int ox, oy;
	char key;
	
	do{
		//Инициализируем массив
		sprintf(mas[0], "####################");
		for(i = 1; i < 9; i++){
			sprintf(mas[i], "#                  #");
		}
		sprintf(mas[9], "####################");
		
		mas[y][x] = '@';
		
		for(i = 0; i < 10; i++){
			printf("%s\n", mas[i]);
		}
		
		key = getch();
		
		ox = x;
		oy = y;
		if(key == 'w') y--;
		if(key == 's') y++;
		if(key == 'a') x--;
		if(key == 'd') x++;
		
		if (mas[y][x] == '#') {
			x = ox;
			y = oy;
		}
		
		system("cls");
		
	}
	while(key != 'e');
	
	return 0;
}
