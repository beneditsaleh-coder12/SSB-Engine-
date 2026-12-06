#include"../Runtime/Engine/Include/SSB/Engine/Engine.h"

int main()
{
	Engine engine;

	if (!engine.Initialize())
	{
		return -1;
	}
	engine.Run();

	engine.ShutDown();

	return 0;
}