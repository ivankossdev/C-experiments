#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma warning(disable : 4996)

#define w 65
#define h 25

// Массив игрового поля
char mas[h][w + 1] = { '\0' };

void Init(void) {

	// Инициализируем 1 строку знаком #
	for (int i = 0; i < w; i++) {
		mas[0][i] = '#';
	}
	mas[0][w] = '\0';
	
	// Копируем 1ю строку в остальные сроки массива 
	strncpy(mas[1], mas[0], w + 1);

	// Меняем символ # на символ пробела со второго по предпоследний элемент строки
	for (int i = 1; i < w - 1; i++) {
		mas[1][i] = ' ';
	}

	// Копируем измененную строку в останльные строки массива 
	for (int i = 2; i < h; i++) { 
		strncpy(mas[i], mas[1], w + 1);
	}

}

void Show(void) {
	for (int i = 0; i < h; i++) {
		printf("%s\n", mas[i]);
	}
	
}

int main(int argc, char* argv[]) {
	Init();
	Show();
	return 0;
} 