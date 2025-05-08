#define width 25
#define height 10 

static char rectangle[height][width];
typedef struct {
	int x;
	int y;
}TCoord;

extern TCoord point;
void CreateRectangle(void);
void SetObj(TCoord * pnt, char ch);
void Draw(void);
void ClearRectangle(void);
void Movie(void);