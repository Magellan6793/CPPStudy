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

	int ExcuteMoveTick;
	int MoveTick;
} Character;

Character Player { 1, 1, 'P', 0, 0, 0, 0 };
Character Monster { 8, 8, 'M', 0, 0, 10, 0 };

int Key = 0;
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
	Key = 0;
	if (_kbhit())
	{
		Key = _getch();
		Key = tolower(Key);
	}
}

void Tick()
{
	Player.NextLocation.Y = Player.Location.Y, Player.NextLocation.X = Player.Location.X;
	Monster.NextLocation.Y = Monster.Location.Y, Monster.NextLocation.X = Monster.Location.X;

	if (Key == 'w')
	{
		Player.NextLocation.Y--;
	}
	if (Key == 's')
	{
		Player.NextLocation.Y++;
	}
	if (Key == 'a')
	{
		Player.NextLocation.X--;
	}
	if (Key == 'd')
	{
		Player.NextLocation.X++;
	}

	if (Map[Player.NextLocation.Y][Player.NextLocation.X] == 0)
	{
		if (Player.NextLocation.Y > 0 && Player.NextLocation.Y < SIZE_Y && Player.NextLocation.X > 0 && Player.NextLocation.X < SIZE_X)
		{
			Player.Location.Y = Player.NextLocation.Y;
			Player.Location.X = Player.NextLocation.X;
		}
	}

	Monster.MoveTick++;

	if (Monster.MoveTick % Monster.ExcuteMoveTick == 0)
	{
		Monster.NextLocation.Y += (rand() % 3) - 1;
		Monster.NextLocation.X += (rand() % 3) - 1;

		if (Map[Monster.NextLocation.Y][Monster.NextLocation.X] == 0)
		{
			if (Monster.NextLocation.Y > 0 && Monster.NextLocation.Y < SIZE_Y && Monster.NextLocation.X > 0 && Monster.NextLocation.X < SIZE_X)
			{
				Monster.Location.Y = Monster.NextLocation.Y;
				Monster.Location.X = Monster.NextLocation.X;
			}
		}

		Monster.MoveTick = 0;
	}

	if (Player.Location.Y == Monster.Location.Y && Player.Location.X == Monster.Location.X)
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
			if (y == Player.Location.Y && x == Player.Location.X)
			{
				cout << Player.Shape;
			}
			else if (y == Monster.Location.Y && x == Monster.Location.X)
			{
				cout << Monster.Shape;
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