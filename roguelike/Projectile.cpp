#include "Projectile.h"

Projectile::Projectile(int x, int y, int velocity, ActorLevel currentlevel, SDL_Surface* gNewImage) : Actor(x, y, gNewImage)
{
	position.x = x;
	position.y = y;
	switch (currentlevel)
	{
	case LVL_1:
		maxVelocity = velocity;
		break;
	case LVL_2:
		maxVelocity = velocity + 60;
		break;
	case LVL_3:
		maxVelocity = velocity + 90;
		break;
	default:
		maxVelocity = velocity;
		break;
	}

	xVelocity = 0;
	yVelocity = 0;

	gImage = gNewImage;

	position.w = gNewImage->w;
	position.h = gNewImage->h;

	level = currentlevel;
	LifeTime = SDL_GetTicks();
}

SDL_Rect Projectile::GetDircetion()
{
	int Directionx = 0;
	int Directiony = 0;
	switch(level)
	{
	case LVL_1:
		Directionx = position.x + 500;
		Directiony = position.y;
		break;
	case LVL_2:
		Directionx = position.x - 500;
		Directiony = position.y;
		break;
	case LVL_3:
		Directionx = position.x + 500;
		Directiony = position.y + 3;
		break;
	default:
		break;
	}
	SDL_Rect Direction;
	Direction.x = Directionx;
	Direction.y = Directiony;
	return Direction;
}

Projectile::~Projectile()
{
	SDL_FreeSurface(gImage);
	gImage = NULL;
}

void Projectile::move(int xTarget, int yTarget, int timePerFrame)
{
	xVelocity = xTarget - position.x;
	yVelocity = yTarget - position.y;

	if (xVelocity > maxVelocity) {
		xVelocity = maxVelocity;
	}
	if (xVelocity < -maxVelocity) {
		xVelocity = -maxVelocity;
	}
	if (yVelocity > maxVelocity) {
		yVelocity = maxVelocity;
	}
	if (yVelocity < -maxVelocity) {
		yVelocity = -maxVelocity;
	}

	position.x += (xVelocity / (1000 / (timePerFrame + 1)));
	position.y += (yVelocity / (1000 / (timePerFrame + 1)));
}

void Projectile::onOverlap()
{
	collide = true;
}

bool Projectile::isAlive()
{
	if (collide) {
		return false;
	}

	int time_Since_Creation = SDL_GetTicks() - LifeTime;
	if (time_Since_Creation > 15000) {
		return false;
	}
	return true;
}
