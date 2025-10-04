#pragma once

//Headers to include
#include "MainUtils.h"

class Paddle
{
public:
	Paddle(SDL_Renderer* renderer, bool isRightPaddleSet, bool isAiSet);
	Paddle(SDL_Renderer* renderer, bool isRightPaddleSet, bool isAiSet, float speedSet) : Paddle(renderer, isRightPaddleSet, isAiSet) { speed = speedSet; };
	void Update(float frameSpeed);
	void SetDirection(int directionSet);
	void setYPos(float positionSet) { position.y = positionSet <= 0 ? 0 : positionSet >= SCREEN_HEIGHT - height ? SCREEN_HEIGHT - height : positionSet; }
	bool GetIsRightPaddle() { return isRightPaddle; }

	void SetAi(bool status) { isAi = status; }
	SDL_Rect* GetTestRect() { return &testThing; }
	SDL_Rect* GetRect() { return &paddleRect; }

	void Render() { SDL_RenderCopy(rendererInstance, paddleTexture, &paddleImgSrcRect, &paddleRect); }

private:
	bool isRightPaddle = false;
	bool isAi = false;

	int width = 0; int height = 140;

	const char* PADDLE_IMAGE_DIRECTORY = "Resources/Images/Paddle.png";

	int direction = 0;
	float speed, edgeOffset;
	Vector2 position;

	//Loads the paddle texture
	SDL_Texture* paddleTexture = nullptr;
	SDL_Renderer* rendererInstance = nullptr;
	SDL_Surface* paddleTempSurface = IMG_Load(PADDLE_IMAGE_DIRECTORY);
	SDL_Rect paddleImgSrcRect = { 0, 0, 8, 64 };

	SDL_Rect paddleRect;
	SDL_Rect testThing;

};

