#include "main.h"

#pragma warning(disable : 4996)


int main(int argc, char** argv) {

	TCharPosition charPos;
	InitFrame(yR, xR);
	PrintStringOneBySimvol("34563456200000982341236767654351234567890123456", &charPos);

	SlowFilling('+', 0);
	SlowFilling('-', 0);
	SlowFilling(' ', 0);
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

