#pragma once
#include "Actor.h"
#include "SDL.h"

class Projectile :
    public Actor
{
private:
	int LifeTime;
	bool collide = false;
public:
	SDL_Rect position;
	int xVelocity;
	int yVelocity;
	int maxVelocity;

	ActorLevel level;
	Projectile(int x, int y, int velocity, ActorLevel level, SDL_Surface* gNewImage);
	~Projectile();
	SDL_Rect GetDircetion();
	void move(int xTarget, int yTarget, int timePerFrame);
	void onOverlap();
	bool isAlive();
};

