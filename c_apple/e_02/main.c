#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>

typedef struct{
	int x;
	int y;
}TPoint;

void SetCoord(TPoint * point, int x, int y){
	point->x = x;
	point->y = y;
}

void ShowCoord(TPoint * coord){
	printf("x = %d\ny = %d\n", coord->x, coord->y);
}

int SumCoord(TPoint * coord){
	return coord->x + coord->y;
}

int main(int argc, char* argv[]) {
	TPoint coord;
	SetCoord(&coord, 10, 20);
	ShowCoord(&coord);
	printf("%d\n", SumCoord(&coord));
	return 0;
}
