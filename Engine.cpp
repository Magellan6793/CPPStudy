#include <iostream>
#include <conio.h>
#include "Engine.h"
#include "Battle.h"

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

Character Player{ 1, 1, 'P', 0, 0, 100, 30, 10, 0, 0, 0, 0 };
Character Monster{ 8, 8, 'M', 0, 0, 0, 0, 0, 0, 0, 10, 0 };

int KillCount = 0;

int Key = 0;
bool bRunning = true;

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
	if (Monster.HP <= 0)
	{
		MonsterSpawnAndInit();
	}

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
		if (Battle())
		{
			cout << "승리!\n";
			PressAnyKeyToContinue();
			KillCount++;
			bRunning = true;
		}
		else
		{
			cout << "패배...\n";
			PressAnyKeyToContinue();
			bRunning = false;
		}
	}
}

void Render()
{
	system("cls");

	if (!bRunning)
	{
		cout << "최종 결과\n\n";
	}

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

	cout << "\n현재 플레이어의 HP : " << Player.HP << '\n';
	cout << "처치한 몬스터의 수 : " << KillCount;
}

void MonsterSpawnAndInit()
{
	Monster.Location.Y = 1 + (rand() % 8);
	Monster.Location.X = 1 + (rand() % 8);
	while (Map[Monster.Location.Y][Monster.Location.X] != 0 && (Monster.Location.Y != Player.Location.Y && Monster.Location.Y != Player.Location.X))
	{
		Monster.Location.Y = 1 + (rand() % 8);
		Monster.Location.X = 1 + (rand() % 8);
	}

	Monster.HP = 25 + (rand() % 26);
	Monster.Attack = 15 + (rand() % 11);
	Monster.Defense = 3 + (rand() % 4);
	Monster.ExcuteMoveTick = 5 + (rand() % 11);
}

void PressAnyKeyToContinue()
{
	cout << "아무 키나 눌러 계속 진행합니다.\n";
	_getch();
}