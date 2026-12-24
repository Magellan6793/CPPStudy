#define SIZE_Y 10
#define SIZE_X 10

extern int Map[SIZE_Y][SIZE_X];

extern char MapData[10];

struct Vector2D
{
	int Y;
	int X;
};

typedef struct _Character
{
	Vector2D Location;
	char Shape;

	Vector2D NextLocation;

	int HP;
	int Attack;
	int Defense;

	int Action;
	float DamagePercent;

	int ExcuteMoveTick;
	int MoveTick;
} Character;

extern Character Player;
extern Character Monster;

extern int KillCount;

extern int Key;
extern bool bRunning;

void Input();
void Tick();
void Render();

void MonsterSpawnAndInit();
void PressAnyKeyToContinue();