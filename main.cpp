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

	int HP = 0;
	int Attack;
	int Defense;

	int Action;
	float DamagePercent;

	int ExcuteMoveTick;
	int MoveTick;
} Character;

Character Player { 1, 1, 'P', 0, 0, 100, 30, 10, 0, 0, 0, 0 };
Character Monster { 8, 8, 'M', 0, 0, 0, 0, 0, 0, 0, 10, 0 };

int Key = 0;
bool bRunning = true;

void Input();
void Tick();
void Render();

void MonsterSpawnAndInit();
void PressAnyKeyToContinue();

bool Battle();
void PlayerTurn();
void MonsterTurn();

int main()
{
	srand((unsigned int)time(nullptr));

	while (Player.HP > 0)
	{
		while (bRunning)
		{
			Input();
			Tick();
			Render();
		}

		if (Battle())
		{
			cout << "승리!\n";
			PressAnyKeyToContinue();
			bRunning = true;
		}
		else
		{
			cout << "패배...";
		}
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

	cout << "현재 플레이어의 HP : " << Player.HP;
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

	bool bWait = true;
	while (bWait)
	{
		if (_kbhit())
		{
			bWait = false;
		}
	}
}

bool Battle()
{
	cout << "\n\n적을 만났습니다!\n";
	PressAnyKeyToContinue();

	system("cls");
	while (Player.HP > 0 && Monster.HP > 0)
	{
		cout << "===================================\n\n";

		cout << "플레이어의 HP : " << Player.HP << '\n';
		cout << "적의 HP : " << Monster.HP << "\n\n";

		cout << "무엇을 하시겠습니까?\n1 : 공격 / 2 : 방어\n";
		cin >> Player.Action;

		system("cls");

		if (Player.Action < 1 || Player.Action > 2)
		{
			cout << "잘못된 입력입니다.\n\n";
			continue;
		}

		Monster.Action = (rand() % 2) + 1;

		PlayerTurn();
		if (Monster.HP > 0)
		{
			MonsterTurn();
		}
	}

	cout << "===================================\n\n";
	return Player.HP > 0;
}

void PlayerTurn()
{
	Player.DamagePercent = (float)(rand() % 100) / 100.0f;

	cout << "플레이어의 ";
	if (Player.Action == 1)
	{
		cout << "공격!";
	}
	else
	{
		cout << "방어!";
	}
	cout << '\n';

	cout << "적의 HP : " << Monster.HP << " => ";

	int Damage = (int)(Player.Attack * Player.DamagePercent) + 1;
	if (Player.Action == 2)
	{
		Damage *= 0.5;
	}
	if (Monster.Action == 2)
	{
		Damage -= Monster.Defense;
	}
	if (Damage < 0)
	{
		Damage = 0;
	}

	Monster.HP -= Damage;
	if (Monster.HP < 0)
	{
		Monster.HP = 0;
	}

	cout << Monster.HP << "(-" << Damage << ")\n\n";
}

void MonsterTurn()
{
	Monster.DamagePercent = (float)(rand() % 100) / 100.0f;
	
	cout << "적의 ";
	if (Monster.Action == 1)
	{
		cout << "공격!";
	}
	else
	{
		cout << "방어!";
	}
	cout << '\n';

	cout << "플레이어의 HP : " << Player.HP << " => ";

	int Damage = (int)(Monster.Attack * Monster.DamagePercent) + 1;
	if (Monster.Action == 2)
	{
		Damage *= 0.5;
	}
	if (Player.Action == 2)
	{
		Damage -= Player.Defense;
	}
	if (Damage < 0)
	{
		Damage = 0;
	}

	Player.HP -= Damage;
	if (Player.HP < 0)
	{
		Player.HP = 0;
	}

	cout << Player.HP << "(-" << Damage << ")\n\n";
}