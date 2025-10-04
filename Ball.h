#pragma once

//Libraries to include
#include <SDL_mixer.h>
//Headers to include
#include "Game.h"

class Ball
{
public:
	Ball(SDL_Renderer* renderer, class UserInterface *uiInstanceSet);
	void Update(Paddle *leftPaddle, Paddle *rightPaddle, float frameSpeed);
	void Reset();

	SDL_Rect* GetRect() { return &ballRect; }

	void Render() { SDL_RenderCopy(rendererInstance, ballTexture, &ballImgSrcRect, &ballRect); }

	void BallShutdown() { Mix_FreeChunk(ballSounds); }

private:
	int size = 20;

	Vector2 position, velocity;

	const float START_SPEED = 4.75f;
	const float MAX_SPEED = 7.5f;
	const float SPEED_INCREMENT = 0.05f;		//How much the speed of the ball increases for every paddle hit

	const int TOP_BOTTOM_OFFSET_CHECK = 5;
	const float MAX_EDGE_VELOCITY = 0.75f;		//How much the edge of the paddle affects the velocity
	const float MIN_RANDOMNESS = 0.08f;			//Randomness applied to the ball velocity when hitting the center of the paddle
	const float MAX_RANDOMNESS = 0.2f;			//Randomness applied to the ball velocity when hitting the edge of the paddle

	float speed;

	void HandleCollision(Paddle* paddleInstance);
	void calculateVelocity(Paddle* paddleInstance);

	void applyEdgeVelocityMultiplier(Paddle* paddleInstance);

	void CheckForGoal();

	SDL_Rect ballRect;
	Mix_Chunk* ballSounds = nullptr;

	//Loads the ball texture
	const char* BALL_IMAGE_DIRECTORY = "Resources/Images/Ball.png";
	SDL_Texture* ballTexture = nullptr;
	SDL_Renderer* rendererInstance = nullptr;
	SDL_Surface* ballTempSurface = IMG_Load(BALL_IMAGE_DIRECTORY);
	SDL_Rect ballImgSrcRect = { 0, 0, 8, 8 };

	class UserInterface* uiInstance;

	const char* WALL_BOUNCE_SOUND_DIRECTORY = "Resources/Audio/wallBounce.wav";
	const char* PADDLE_BOUNCE_SOUND_DIRECTORY = "Resources/Audio/paddleBounce.wav";
	const char* SCORE_GOAL_SOUND_DIRECTORY = "Resources/Audio/scoreGoal.wav";

};

