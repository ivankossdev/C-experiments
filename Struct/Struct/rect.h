#define width 25
#define height 10 

char rectangle[height][width + 1];
typedef struct {
	int x;
	int y;
}TCoord;

extern TCoord point;
void CreateRectangle(void);
void SetObj(TCoord* pnt, int x, int y);
void Draw(void);
void ClearRectangle(void);