

//Headers to include
#include "Game.h"

#define TARGET_FPS 60

bool Game::Init()
{

	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)		//Initialise video and audio
		return false;

	window = SDL_CreateWindow("Pong - ReMiX", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);	//Window Creation

	if (!window)
		return false;

	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);			//Renderer Creation
	if (!renderer)
		return false;

	if (TTF_Init() != 0)	//Font initialisation
		return false;

	Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);

	//Paddle initialisation
	leftPaddle = new Paddle(renderer, false, false);
	rightPaddle = new Paddle(renderer, true, false);

	//UI initialisation	
	uiInstance = new UserInterface(renderer, this);

	//Ball initialisation
	ballInstance = new Ball(renderer, uiInstance);

	currentScene = 0;

	//Seed the rand
	std::srand(std::time(nullptr));

	return true;
}

void Game::GameLoop()
{

	const double frameDelay = 1000.0 / TARGET_FPS;
	Uint64 frameStart = 0; 
	double frameTime = 0.0;
	double currentFrameRate = 1.0;

	while (isRunning)
	{
		frameStart = SDL_GetPerformanceCounter();

		HandleEvents();
		Update();
		Render();

		frameTime = static_cast<double>(SDL_GetPerformanceCounter() - frameStart) / SDL_GetPerformanceFrequency() * 1000.0;

		if (frameTime > 0.0) {
			currentFrameRate = 1000.0 / frameTime;
		}

		frameSpeed = (TARGET_FPS / currentFrameRate);
		//std::cout << currentFrameRate << std::endl;		//Outputs the games fps
		//std::cout << frameSpeed << std::endl;				//Outputs the framespeed calculated from the fps
	}
}

void Game::HandleEvents()
{
	SDL_Event eventInstance;

	while (SDL_PollEvent(&eventInstance))
	{
		if (eventInstance.type == SDL_QUIT)
			isRunning = false;

		if (currentScene != 1 && eventInstance.type == SDL_KEYDOWN)
		{
			switch (eventInstance.key.keysym.sym)
			{
			case SDLK_w:
			case SDLK_UP:
			{
				uiInstance->ChangeSelect(true);
				break;
			}
			case SDLK_s:
			case SDLK_DOWN:
			{
				uiInstance->ChangeSelect(false);
				break;
			}
			case SDLK_RETURN:
			{
				currentScene = uiInstance->GetCurrentOption();
				uiInstance->ChangeScene(currentScene);
			}
			}
		}
	}

	const Uint8* keyStates = SDL_GetKeyboardState(NULL);

	if (keyStates[SDL_SCANCODE_ESCAPE])		//Exit game on escape
		isRunning = false;

	switch (currentScene)
	{


	//Game
	case 1:
		{
			//Reset paddle directions
			leftPaddle->SetDirection(0);
			rightPaddle->SetDirection(0);

			//Left paddle movement / player 2
			if (keyStates[SDL_SCANCODE_W])			//Up
				leftPaddle->SetDirection(1);

			if (keyStates[SDL_SCANCODE_S])			//Down
				leftPaddle->SetDirection(-1);
			//Right paddle movement
			if (keyStates[SDL_SCANCODE_UP])			//Up
				rightPaddle->SetDirection(1);

			if (keyStates[SDL_SCANCODE_DOWN])		//Down
				rightPaddle->SetDirection(-1);

			break;
		}
	//Ai game
	case 3:
	{
		//Reset paddle directions
		leftPaddle->SetDirection(0);
		rightPaddle->SetDirection(0);

		//Right paddle movement
		if (keyStates[SDL_SCANCODE_UP] || keyStates[SDL_SCANCODE_W])			//Up
			rightPaddle->SetDirection(1);

		if (keyStates[SDL_SCANCODE_DOWN] || keyStates[SDL_SCANCODE_S])		//Down
			rightPaddle->SetDirection(-1);

		break;
	}
	}
}

void Game::Update()
{
	switch (currentScene)
	{
		//Main menu
		case 0:
		{

			break;
		}
		//Game
		case 1:
		case 3:
		{
			if (currentScene == 3) leftPaddle->setYPos((ballInstance->GetRect()->y + ballInstance->GetRect()->h / 2) - (leftPaddle->GetRect()->h / 2));
			leftPaddle->Update(frameSpeed);
			rightPaddle->Update(frameSpeed);
			ballInstance->Update(leftPaddle, rightPaddle, frameSpeed);		
			break;
		}
	}
}

void Game::Render()
{
	SDL_SetRenderDrawColor(renderer, 20, 15, 17, 255);
	SDL_RenderClear(renderer);

	switch (currentScene)
	{
		case 0:
		case 2:
		{
			uiInstance->Render(frameSpeed);

			break;
		}

		//Game scene
		case 1:
		case 3:
		{
			uiInstance->RenderBackground();

			//Debug for showing the x position of the paddles
			//SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
			//SDL_RenderFillRect(renderer, leftPaddle->GetTestRect());
			//SDL_RenderFillRect(renderer, rightPaddle->GetTestRect());
			 
			//Debug for showing the location of the score counter
			//SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
			//SDL_RenderFillRect(renderer, uiInstance->getTextRect());

			//Draws paddles
			leftPaddle->Render();
			rightPaddle->Render();

			uiInstance->Render(frameSpeed);

			//Draws ball
			ballInstance->Render();

			break;
		}
	}

	SDL_RenderPresent(renderer);
}

void Game::Close()
{
	ballInstance->BallShutdown();
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	Mix_CloseAudio();
	TTF_Quit();
	SDL_Quit();
}