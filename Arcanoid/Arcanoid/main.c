#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>
#include <math.h>
#include <corecrt_math_defines.h>
#pragma warning(disable : 4996)

#define width 65
#define height 25

// Массив игрового поля
char mas[height][width + 1] = { '\0' };

typedef struct {
	int x, y, w;
} TRacket;

typedef struct {
	float x, y;
	int ix, iy;
	float alfa;
	float speed;
} TBall;

TRacket racket;
TBall ball;

void PutBall(void) {
	mas[ball.iy][ball.ix] = '*';
}

void MoveBall(float x, float y) {
	ball.x = x;
	ball.y = y;
	ball.ix = (int)round(ball.x);
	ball.iy = (int)round(ball.y);
}

void AutoMoveBall(void) {

	if (ball.alfa < 0) ball.alfa += M_PI * 2;
	if (ball.alfa > M_PI * 2) ball.alfa -= M_PI * 2;

	TBall bl = ball; //старое положение шарика 
	 
	MoveBall(ball.x + cos(ball.alfa) * ball.speed, 
			 ball.y + sin(ball.alfa) * ball.speed);

	if ((mas[ball.iy][ball.ix] == '#') || (mas[ball.iy][ball.ix] == '@')) 
	{
		if ((ball.ix != bl.ix) && (ball.iy != bl.iy)) 
		{
			if (mas[bl.iy][ball.ix] == mas[ball.iy][bl.ix]) {
				bl.alfa = bl.alfa + M_PI;
			}
			else {
				if (mas[bl.iy][ball.ix] == '#')
				{
					bl.alfa = (2 * M_PI - bl.alfa) + M_PI;
				}
				else 
				{
					bl.alfa = (2 * M_PI - bl.alfa);
				}
			}
		}
		else if (ball.iy == bl.iy) {
			bl.alfa = (2 * M_PI - bl.alfa) + M_PI; 
		}
		else {
			bl.alfa = (2 * M_PI - bl.alfa);
		}

		ball = bl;
		AutoMoveBall();
	}

}

void InitBall(void) {
	MoveBall(0, 0);
	ball.alfa = -1;
	ball.speed = 0.4;
}

void InitRacket(void) {
	racket.w = 7;
	racket.x = (width - racket.w) / 2;
	racket.y = height - 1;
}

void PutRacket(void) {
	if (racket.x > (racket.x + racket.w) || racket.x < 0)
		racket.x = width;
	if (racket.y > height - 1) {
		racket.y = height - 1;
	}
	for (int i = racket.x; i < racket.x + racket.w; i++) {
		mas[racket.y][i] = '@';
	}
}

void Init(void) {

	// Инициализируем 1 строку знаком #
	for (int i = 0; i < width; i++) {
		mas[0][i] = '#';
	}
	mas[0][width] = '\0';
	
	// Копируем 1ю строку в остальные сроки массива 
	strncpy(mas[1], mas[0], width + 1);

	// Меняем символ # на символ пробела со второго по предпоследний элемент строки
	for (int i = 1; i < width - 1; i++) {
		mas[1][i] = ' ';
	}

	// Копируем измененную строку в останльные строки массива 
	for (int i = 2; i < height; i++) { 
		strncpy(mas[i], mas[1], width + 1);
	}
}

void Show(void) {
	for (int i = 0; i < height; i++) {
		printf("%s", mas[i]);
		if (i < height - 1) {
			printf("\n");
		}
	}
	
}

void MoveRacket(int x) {
	racket.x = x;
	if (racket.x <= 1)
		racket.x = 1;
	if ((racket.x + racket.w) >= width)
		racket.x = width - racket.w - 1;
}

// Устанавливаем курсор в позицию 0, 0 для очиски игрового поля
void SetCur(int x, int y) {
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

int main(int argc, char* argv[]) {
	BOOL run = FALSE;

	InitRacket();
	InitBall();


	do {
		SetCur(0, 0);

		if (run) AutoMoveBall();
		if (ball.iy >= height) run = FALSE;

		Init();

		PutRacket();
		PutBall();
		Show();
		
		if (GetKeyState('A') < 0) MoveRacket(racket.x - 1);
		if (GetKeyState('D') < 0) MoveRacket(racket.x + 1);
		if (GetKeyState('W') < 0) run = TRUE;
		if (!run) {
			InitRacket();
			InitBall();
			MoveBall(racket.x + racket.w / 2, racket.y - 1);
		}

		Sleep(10);

	} while (GetKeyState(VK_ESCAPE) >= 0);



	return 0;
} 