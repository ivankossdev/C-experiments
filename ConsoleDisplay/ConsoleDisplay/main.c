#include "main.h"
#pragma warning(disable : 4996)

typedef struct {
	int posx;
	int posy;
}Tpoint;

Tpoint pos;
void PrintTPoint(Tpoint * p) {
	printf("%d\n%d\n", p->posx, (*p).posy);
}

int main(int argc, char** argv) {

	//pos.posx = 100;
	//pos.posy = 200;
	//PrintTPoint(&pos);
	

	int i, column, row, count;
	InitFrame(yR, xR);
	for(row = 0; row < 3; row++){
		count = 1;
		for(column = 0; column < 10; column++, count++){
			for(i = 0; i < count; i++){
				SimvolBuilder(i, column, row);
				DrawObj();
				Sleep(50);
				system("cls");
			}
		}	
	}
	
	//DrawObj();
	//SlowAnimate('+', 0);
	//SlowAnimate('-', 0);
	//SlowAnimate(' ', 0);
	//char string[32] = {'0'};
	//strcpy(string, "0123456789");
	//InitFrame(yR, xR);
	//StringBuilder(string);
	//DrawObj();

	//CreateFontCode("_font_sample.txt");

	printf("For exit press any key");
	printf(" %c", getch());

	return 0;
}

