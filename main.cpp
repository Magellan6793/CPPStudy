#include <iostream>
#include <conio.h>
#include "Engine.h"
#include "Battle.h"

using namespace std;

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
			cout << "½Â¸®!\n";
			PressAnyKeyToContinue();
			bRunning = true;
		}
		else
		{
			cout << "ÆÐ¹è...";
		}
	}

	return 0;
}