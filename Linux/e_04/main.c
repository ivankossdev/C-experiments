#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#define map_w 40
#define map_h 15
#define first_str 0
#define last_char map_w - 1

char map[map_h][map_w];

void ClearMap(void){
	for(int x = 0; x < last_char; x++){
		map[first_str][x] = '.';
	}

	map[first_str][last_char] = '\0';

	for(int y = 1; y < map_h; y++){
		strcpy(map[y], map[first_str]);
	}

}

void ShowMap(void){
	for(int y = 0; y < map_h; y++){
		printf("%s\n", map[y]);
	}
}

typedef struct{
	int x, y;
	int h, w;
}TObj;

TObj rect;

void SetObjPos(TObj * obj, int y, int x){
	obj->x = x;
	obj->y = y;
}

void InitObj(TObj * obj, int yPos, int xPos, int h, int w){
	SetObjPos(obj, yPos, xPos);
	obj->h = h;
	obj->w = w;
}

void PutObjOnMap(TObj * obj){
	for(int i = obj->x; i < obj->x + obj->w; i++)
		for(int j = obj->y; j < obj->y + obj->h; j++)
			map[j][i] = '@';
}

typedef struct{
	bool right, left, up, down;
}TMov;

TMov moveRect = { true, false, false, false};

void SetAllFalse(TMov * mov){
	mov->right = false;
	mov->left = false;
	mov->up = false;
	mov->down = false;
}

void MovieObj(TObj * obj, TMov * mov){
	int x, y; x = 1; y = 1;

	while (true)
	{
		ClearMap();
		InitObj(obj, y, x, 2, 3);
		PutObjOnMap(obj);
		ShowMap();
		usleep(50000);
		system("clear");
		
		if(mov->right) x++;
		if(mov->left) x--;
		if(mov->down) y++;
		if(mov->up) y--;
		if(x >= last_char - obj->w - 1) { 
			SetAllFalse(mov); 
			mov->left = true; 
			y++;
		}
		if(x <= 1) { 
			SetAllFalse(mov); 
			mov->right = true; 
			y++;
		}

		if(y > map_h -1 - obj->h) {
			//SetAllFalse(mov);
			mov->up = true;
			
		}
		if(y < 1){
			SetAllFalse(mov);
			mov->right = true;
		}

	}
	

}

int main(int argc, char* argv[]) {
	system("clear");
	ClearMap();
	ShowMap();
	usleep(500000);
	system("clear");
	MovieObj(&rect, &moveRect);

	return 0;
}
