#include "Animation.h"

Animation::Animation(int timePerFrame, SDL_Surface* firstFrame)
{
	TPF = timePerFrame;
	frames.push_back(firstFrame);
	iter = frames.begin();
}

void Animation::addNewFrame(SDL_Surface* frame)
{
	frames.push_back(frame);
}

SDL_Surface* Animation::advanceTime(int timePassed)
{
	TSLF += timePassed;

	if (TSLF > TPF) {
		iter++;

		if (iter == frames.end()) {
			iter = frames.begin();
		}

		TSLF = TSLF - TPF;
	}

	return *iter;
}

bool Animation::clearAnimation()
{
	std::list<SDL_Surface*>::iterator clearIter = frames.begin();

	for (; clearIter != frames.end(); clearIter++) {
		SDL_FreeSurface(*clearIter);
	}

	frames.clear();

	return true;
}