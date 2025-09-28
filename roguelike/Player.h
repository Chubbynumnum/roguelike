#pragma once
#include "Actor.h"
#include "SDL_mixer.h"
class Player :
    public Actor
{
private:
	int xVelocity;
	int yVelocity;
	
public:
	int hp;
	int tempyVelocity = 0;
	int tempxVelocity = 0;
	int maxVelocity;
	float xp = 0;
	int level = 0;
	SDL_Surface* gImage;
	Mix_Music* damageSound;
	SDL_Rect position;
	Player(int x, int y, int velocity, SDL_Surface* gNewImage, Mix_Music* sound);
	~Player();
	void move(int xTarget, int yTarget, int timePerFrame);
	void onOverlap();
	bool isAlive();
};

