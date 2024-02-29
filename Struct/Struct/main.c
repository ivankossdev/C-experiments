#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "rect.h"

#pragma warning(disable : 4996)


int main(int argc, char* argv[]) {
	
	CreateRectangle();

	do {
		SetObj(&point, 2, 4);
		Draw();
		Sleep(100);
		system("cls");
		ClearRectangle();
		Draw();
		Sleep(100);
		system("cls");
	} while (GetKeyState(VK_ESCAPE) >= 0);

	return 0;
}