#include "Player.h"


Player::Player(int x, int y, int velocity, SDL_Surface* gNewImage, Mix_Music* sound) : Actor(x, y, gNewImage)
{
	position.x = x;
	position.y = y;

	maxVelocity = velocity;

	xVelocity = 0;
	yVelocity = 0;

	gImage = gNewImage;
	damageSound = sound;

	position.w = gNewImage->w;
	position.h = gNewImage->h;

	hp = 100;
}

Player::~Player()
{
	SDL_FreeSurface(gImage);
	gImage = NULL;
	Mix_FreeMusic(damageSound);
	damageSound = NULL;
}

void Player::move(int xTarget, int yTarget, int timePerFrame)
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

void Player::onOverlap()
{
	hp -= 5;
	Mix_PlayMusic(damageSound, 0);
}

bool Player::isAlive()
{
	if (hp > 0) {
		return true;
	}

    return false;
}
