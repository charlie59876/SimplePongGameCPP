#pragma once

//Headers to include
#include "Paddle.h"
#include "Ball.h"
#include "UserInterface.h"
#include "MainUtils.h"
//Libraries to include
#include <SDL_image.h>
#include <ctime>

class Game
{
public:
	//Game();
	bool Init();
	void GameLoop();
	void LoadGameScene(int sceneNumber) { currentScene = sceneNumber; }
	void Close();

	//SDL_Renderer *GetRenderer() { return renderer; }

private:
	void HandleEvents();
	void Update();
	void Render();

	bool isRunning = true;

	//Sdl rendering
	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;

	int currentScene = 0;

	class Paddle* leftPaddle, * rightPaddle;
	class Ball* ballInstance;
	class UserInterface* uiInstance;

	float frameSpeed = 1.f;

};