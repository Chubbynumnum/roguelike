#include <stdio.h>
#include <list>
#include "SDL.h"
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "Actor.h"
#include "Player.h"
#include "Opponent.h"
#include "Camera.h"


#pragma once
class GamePlay
{
private:

	SDL_Surface* gBackground = NULL;
	SDL_Rect playerKilsMsgPosition;
	SDL_Rect playerHealthMsgPosition;
	SDL_Surface* playerKilsMsg = NULL;
	SDL_Surface* playerHealthMsg = NULL;
	TTF_Font* normalFont = NULL;
	SDL_Color textColor = SDL_Color();

	Camera playerCam;
public:
	int LoadSprites();
	int Update(SDL_Surface*& gScreenSurface, SDL_Window*& gWindow);
	int Close();
};

