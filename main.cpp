#include <iostream>
#include <conio.h>

#define SIZE_Y 10
#define SIZE_X 10

using namespace std;

int Map[SIZE_Y][SIZE_X] =
{
	{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 1, 1, 0, 0, 0, 1},
	{1, 0, 0, 0, 1, 1, 0, 0, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

char MapData[10] = { ' ', '#', };
char PlayerShape = 'P';
char MonsterShape = 'M';

int PlayerY = 1, PlayerX = 1;
int MonsterY = 8, MonsterX = 8, MonsterExcuteMoveTick = 10, MonsterTick = 0;
int NextPlayerY = PlayerY, NextPlayerX = PlayerX;
int NextMonsterY = MonsterY, NextMonsterX = MonsterX;

bool bRunning = true;

void Input();
void Tick();
void Render();

int main()
{
	srand((unsigned int)time(nullptr));

	while (bRunning)
	{
		Input();
		Tick();
		Render();
	}

	return 0;
}

void Input()
{
	int Key = 0;
	if (_kbhit())
	{
		Key = _getch();
		Key = tolower(Key);
	}

	NextPlayerY = PlayerY, NextPlayerX = PlayerX;
	NextMonsterY = MonsterY, NextMonsterX = MonsterX;

	if (Key == 'w')
	{
		NextPlayerY--;
	}
	if (Key == 's')
	{
		NextPlayerY++;
	}
	if (Key == 'a')
	{
		NextPlayerX--;
	}
	if (Key == 'd')
	{
		NextPlayerX++;
	}
}

void Tick()
{
	if (Map[NextPlayerY][NextPlayerX] == 0)
	{
		if (NextPlayerY > 0 && NextPlayerY < SIZE_Y && NextPlayerX > 0 && NextPlayerX < SIZE_X)
		{
			PlayerY = NextPlayerY;
			PlayerX = NextPlayerX;
		}
	}

	MonsterTick++;

	if (MonsterTick % MonsterExcuteMoveTick == 0)
	{
		NextMonsterY += (rand() % 3) - 1;
		NextMonsterX += (rand() % 3) - 1;

		if (Map[NextMonsterY][NextMonsterX] == 0)
		{
			if (NextMonsterY > 0 && NextMonsterY < SIZE_Y && NextMonsterX > 0 && NextMonsterX < SIZE_X)
			{
				MonsterY = NextMonsterY;
				MonsterX = NextMonsterX;
			}
		}

		MonsterTick = 0;
	}

	if (PlayerX == MonsterX && PlayerY == MonsterY)
	{
		bRunning = false;
	}
}

void Render()
{
	system("cls");

	for (int y = 0; y < SIZE_Y; y++)
	{
		for (int x = 0; x < SIZE_X; x++)
		{
			if (y == PlayerY && x == PlayerX)
			{
				cout << PlayerShape;
			}
			else if (y == MonsterY && x == MonsterX)
			{
				cout << MonsterShape;
			}
			else
			{
				cout << MapData[Map[y][x]];
			}
			cout << ' ';
		}
		cout << '\n';
	}
}