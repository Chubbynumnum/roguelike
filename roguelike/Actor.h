#pragma once

#include "SDL.h"

enum ActorLevel {
	LVL_1,
	LVL_2,
	LVL_3,
	Last
};

class Actor
{
public:
	SDL_Rect position;
	SDL_Surface* gImage;

	Actor(int x, int y, SDL_Surface* gNewImage);
	virtual void move(int xTarget, int yTarget, int timePerFrame);
	virtual void onOverlap();
	virtual bool isAlive();
};
