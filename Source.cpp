// A 2D pong-like arcade game

//Headers to include
#include "Game.h"

int main(int argc, char* argv[])
{
    Game gameInstance;

    if (gameInstance.Init())
        gameInstance.GameLoop();
    else
        std::cerr << SDL_GetError();

    gameInstance.Close();

    return 0;
}