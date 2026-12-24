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

int PlayerY = 1, PlayerX = 1;

void PrintMap()
{
	for (int y = 0; y < SIZE_Y; y++)
	{
		for (int x = 0; x < SIZE_X; x++)
		{
			if (y == PlayerY && x == PlayerX)
			{
				cout << 'P';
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

int main()
{
	bool bRunning = true;

	PrintMap();

	while (bRunning)
	{
		int Key;
		Key = _getch();

		int NextY = PlayerY, NextX = PlayerX;
		if (Key == 'W' || Key == 'w')
		{
			NextY--;
		}
		if (Key == 'S' || Key == 's')
		{
			NextY++;
		}
		if (Key == 'A' || Key == 'a')
		{
			NextX--;
		}
		if (Key == 'D' || Key == 'd')
		{
			NextX++;
		}

		if (Map[NextY][NextX] != 1 && NextY > 0 && NextY < SIZE_Y && NextX > 0 && NextX < SIZE_X)
		{
			PlayerY = NextY;
			PlayerX = NextX;
		}

		system("cls");

		PrintMap();
	}

	return 0;
}