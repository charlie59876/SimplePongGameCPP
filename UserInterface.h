#pragma once

//Libraries to include
#include <SDL_ttf.h>
#include <string>
#include <iostream>
//Headers to include
#include "MainUtils.h"

class Game;

class UserInterface
{
public:
	UserInterface(SDL_Renderer* renderer, Game* gameInstanceSet);
	void LoadScene(float frameSpeed);
	void ChangeScene(int sceneSet) { previousScene = currentScene; currentScene = sceneSet; currentSelectedOption = 0; }

	void RenderBackground() { SDL_RenderCopy(rendererInstance, backgroundTexture, &backgroundImgRect, &backgroundRect); }
	void Render(float frameSpeed);

	void GivePoint(bool toRightPlayer);
	void ResetPoints() { rightScore = leftScore = 0; }

	void ChangeSelect(bool isUp);
	int GetCurrentOption();

	//SDL_Rect *getTextRect() { return &textRect; }		//Only needed for some debug shit or smt idk it's literally just the text rect

private:

	//Loads font
	TTF_Font* scoreFont = nullptr;
	TTF_Font* menuFont = nullptr;
	SDL_Color scoreFontColour = { 255, 255, 255 };

	void LoadText(const std::string& text, int textType, int x, int y);

	const char* SCORE_FONT_DIRECTORY = "Resources/Fonts/SunnyspellsRegular.otf";
	const char* MENU_FONT_DIRECTORY = "Resources/Fonts/PastiRegular.otf";

	const char* BACKGROUND_IMAGE_DIRECTORY = "Resources/Images/BackgroundBeta.png";
	const char* SELECT_IMAGE_DIRECTORY = "Resources/Images/Ball.png";

	const int scoreSize = 150;
	const int menuSize = 100;

	int previousScene = 0;
	int currentScene = 0;

	int leftScore = 0;
	int rightScore = 0;
	float impossibleTime = 0;
	std::string impossibleTimeString = "0";
	bool isImpossibleAi = false;

	int currentSelectedOption = 0;

	SDL_Renderer* rendererInstance = nullptr;

	//Loads text texture
	SDL_Surface* textSurface = nullptr;
	SDL_Texture* textTexture = nullptr;
	SDL_Rect textRect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};

	//Loads selection texture
	SDL_Texture* selectTexture = nullptr;
	SDL_Surface* selectTempSurface = IMG_Load(SELECT_IMAGE_DIRECTORY);
	SDL_Rect selectImgSrcRect = { 0, 0, 8, 8 };
	SDL_Rect selectRect;
	int selectSizeDecreace = 30;

	//loads background texture
	SDL_Texture* backgroundTexture = nullptr;
	SDL_Surface* backgroundTempSurface = IMG_Load(BACKGROUND_IMAGE_DIRECTORY);
	SDL_Rect backgroundImgRect = { 0, 0, 120, 72 };
	SDL_Rect backgroundRect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };

	class Game* gameInstance;

};

