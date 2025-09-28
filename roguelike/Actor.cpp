#include "Actor.h"

Actor::Actor(int x, int y, SDL_Surface* gNewImage)
{
	position.x = x;
	position.y = y;

	gImage = gNewImage;

	position.w = gNewImage->w;
	position.h = gNewImage->h;
}


void Actor::move(int xTarget, int yTarget, int timePerFrame)
{
}

void Actor::onOverlap()
{
}

bool Actor::isAlive()
{
	return true;
}