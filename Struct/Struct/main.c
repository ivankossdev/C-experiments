#include <stdio.h>
#include <string.h>
#include "rect.h"

#pragma warning(disable : 4996)


int main(int argc, char* argv[]) {
	
	CreateRectangle();
	SetObj(&point, 2, 4);
	Draw();
	Sleep(1000); 
	system("cls");
	ClearRectangle();
	Draw();

	return 0;
}