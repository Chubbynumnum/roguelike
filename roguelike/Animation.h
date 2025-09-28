#pragma once

#include <list>
#include "SDL.h"

class Animation
{
private:
	std::list<SDL_Surface*> frames;
	std::list<SDL_Surface*>::iterator iter;
	int TPF = 0;	// time per frame in milliseconds
	int TSLF = 0;	// time since last frame in milliseconds

public:
	Animation(int timePerFrame, SDL_Surface* firstFrame);
	void addNewFrame(SDL_Surface* frame);
	SDL_Surface* advanceTime(int timePassed);
	bool clearAnimation();
};
