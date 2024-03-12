#include <stdbool.h>

void AddSimvol(const int *s, int posX, int posY);
void TestSimvol(int *s);
void SetSimvolPosition(char num, int posX, int posY);
void StringBuilder(char *str, int charXPosition, int num_string);

typedef struct {
	int row;
	int column;
	int count;
	bool setZeroCnt;
}TCharPosition;

void PrintStringOneBySimvol(char* string, bool freeze, TCharPosition* pos);
void AddStringTopic(char * string, int posX);