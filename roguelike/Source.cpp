#include "Menu.h"
#include "GamePlay.h"
#include "EndSreen.h"

SDL_Window* gWindow = NULL;
SDL_Surface* gScreenSurface = NULL;


int Init()
{
	//try to load SDL
	if (SDL_Init(SDL_INIT_VIDEO) > 0) {
		//If it failed then print error message
		printf("initialisation erro : %s", SDL_GetError());
		return 1;
	}
	else {
		//If it loaded then make a window
		gWindow = SDL_CreateWindow("Maze", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 1280, 720, SDL_WINDOW_SHOWN);
		gScreenSurface = SDL_GetWindowSurface(gWindow);

		//try to load Audio
		if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
			//if it failed then print error message
			printf("SDL_mixer initialisation error: %s\n", Mix_GetError());
			return 1;
		}
		//try to load SDL_IMG
		if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
			//if it failed then print error message
			printf("SDL_IMG initialisation erro: %s\n", IMG_GetError());
			return 1;
		}
		//try to load SDL_ttf
		if (TTF_Init() == -1)
		{
			printf("SDL_ttf could not initialize! SDL_ttf Error: %s\n", TTF_GetError());
			return 1;
		}
	}
	return 0;
}

void Close()
{
	//deallocate before closing game

	SDL_FreeSurface(gScreenSurface);
	gScreenSurface = NULL;

	SDL_DestroyWindow(gWindow);
	gWindow = NULL;

	IMG_Quit();
	Mix_Quit();
	SDL_Quit();
}



int main(int argc, char* args[])
{
	int loadSDL = Init();
	if (loadSDL == 1) {
		return 1;//return 1 for initialisation error
	}

	bool isRunning = true;

	//"Pages"(menu and gameplay objects) 
	Menu mainMenu;
	GamePlay gameplay;
	EndSreen end;

	while (isRunning) {
		bool endOftheGame = false;
		//Main menu
		mainMenu.LoadSprites();
		if (mainMenu.MenuUpdate(gScreenSurface, gWindow) == 1) {//if this returns 1 then the player want to quit the game
			isRunning = false;
		}
		mainMenu.CloseMenu();//unload menuSprites
		//game
		if (isRunning) {
			gameplay.LoadSprites();
			int response = gameplay.Update(gScreenSurface, gWindow);
			if (response == 1) {//player wanted to quit the game
				isRunning = false;
			}
			else if (response == 2) {// if the player exit the maze
				endOftheGame = true;
			}
			gameplay.Close();//unload GamePlay Sprites
		}
		//end
		if (endOftheGame) {
			end.LoadSprites();

			if (end.Update(gScreenSurface, gWindow) == 1) {//if the player chooses to quit then quit
				isRunning = false;
			}
			end.Close();//unload sprites
		}
	}
	Close();//deallocate what we dont need anymore before closing the game
	return 0;
}