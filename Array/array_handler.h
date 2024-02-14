#define xR 100 //Lenght
#define yR 29  //Weight

void InitFrame(int w, int h);
void Filling(int _y, int _x, char simv, int row);
void DrawObj(void);
void AddSimvol(const int *s, int posX, int posY);
void TestSimvol(int *s);
void SimvolBuilder(int num, int posX, int posY);
void SlowAnimate(char simv, int init);
void StringBuilder(char *str);
