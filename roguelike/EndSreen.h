#include <stdio.h>
#include "SDL.h"
#include "SDL_image.h"
#include "SDL_mixer.h"
#pragma once
class EndSreen
{
private:
	SDL_Surface* gBackground = NULL;
	//SDL_Surface* gPlaybutton = NULL;
	//SDL_Surface* gQuitbutton = NULL;

	//Mix_Music* ClickButton = NULL;
	Mix_Music* VictorSound = NULL;

public:
	//class methods
	int LoadSprites();
	int Update(SDL_Surface*& gScreenSurface, SDL_Window*& gWindow);
	int Close();
};

