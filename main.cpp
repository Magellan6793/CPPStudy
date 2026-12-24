#include <iostream>
#include "Engine.h"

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