#include <iostream>
#include "Engine.h"
#include "Battle.h"

using namespace std;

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