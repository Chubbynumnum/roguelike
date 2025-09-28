#include "Opponent.h"

Opponent::Opponent(int x, int y, int velocity, ActorLevel setLevel, SDL_Surface* gNewImage, Mix_Music* setSound) : Actor(x, y, gNewImage)
{
	position.x = x;
	position.y = y;

	switch (setLevel)
	{
	case LVL_1:
		maxVelocity = velocity;
		break;
	case LVL_2:
		maxVelocity = velocity + 20;
		break;
	case LVL_3:
		maxVelocity = velocity + 60;
		break;
	default:
		maxVelocity = velocity;
		break;
	}

	xVelocity = 0;
	yVelocity = 0;

	gImage = gNewImage;
	sound = setSound;

	position.w = gNewImage->w;
	position.h = gNewImage->h;

	hp = 100;

	lvl = setLevel;
}

Opponent::~Opponent()
{
	SDL_FreeSurface(gImage);
	gImage = NULL;
	Mix_FreeMusic(sound);
	sound = NULL;
}

void Opponent::move(int xTarget, int yTarget, int timePerFrame)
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

void Opponent::onOverlap(int damage)
{
	hp -= damage;
	Mix_PlayMusic(sound, 0);
}

bool Opponent::isAlive()
{
	if (hp <= 0) {
		return false;
	}

	return true;
}