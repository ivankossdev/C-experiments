#define map_w 40
#define map_h 15
#define first_str 0
#define last_char map_w - 1

extern char map[map_h][map_w];
typedef struct{
	int x, y;
	int h, w;
}TObj;

typedef struct{
	bool right, left, up, down;
}TMov;

void ClearMap(void);
void ShowMap(void);
void SetAllFalse(TMov * mov);
void MovieObj(TObj * obj, TMov * mov);