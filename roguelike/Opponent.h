#pragma once
#include<time.h>
#include "SDL.h"
#include "Actor.h"
#include "SDL_mixer.h"

class Opponent :
	public Actor
{
public:
	SDL_Rect position;
	int xVelocity;
	int yVelocity;
	int maxVelocity;
	int hp;
	SDL_Surface* gImage;
	Mix_Music* sound;
	ActorLevel lvl;

	int PlayerDamageTimer = SDL_GetTicks();

	Opponent(int x, int y, int velocity, ActorLevel level, SDL_Surface* gNewImage, Mix_Music* setSound);
	~Opponent();
	void move(int xTarget, int yTarget, int timePerFrame);
	void onOverlap(int damage);
	bool isAlive();
};