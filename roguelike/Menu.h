#include <stdio.h>
#include "SDL_image.h"
#include "SDL_mixer.h"
#include "SDL.h"
#pragma once
class Menu
{
private:

	SDL_Surface* gBackground = NULL;

	Mix_Music* Menumusic = NULL;

public:
	//Class methods
	int LoadSprites();

	int MenuUpdate(SDL_Surface*& gScreenSurface, SDL_Window*& gWindow);

	int CloseMenu();

};

