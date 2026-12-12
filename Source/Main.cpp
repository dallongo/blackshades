/********************> Headers <*****/
#include "Game.h"

/********************> Globals <*****/

Game game;

/********************> main() <*****/
int 	main()
	{


	game.InitGL();

	game.InitGame();

	game.EventLoop();

	game.Dispose();


}
