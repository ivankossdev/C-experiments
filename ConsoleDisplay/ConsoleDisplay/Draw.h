#define xR 100 //Lenght
#define yR 29  //Weight
#define MAX_SIMVOL 44 // Max count simvols 

void InitFrame(int w, int h);
void Filling(int _y, int _x, char simv, int row);
void DrawObj(void);
void SlowFilling(char simv, int init);
extern char pic[yR][xR];