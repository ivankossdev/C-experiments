#include <stdio.h>

typedef struct {
	int x;
	int y;
}TPoint;

void ShowPoints(TPoint *pnt) {
	printf("x = %d\ny = %d\n", pnt->x, pnt->y);
}

int main(int argc, char* argv[]) {
	TPoint point;

	point.x = 1;
	point.y = 2;

	ShowPoints(&point);
	
	return 0;
}