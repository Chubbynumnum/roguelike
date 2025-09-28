#pragma once
#include "SDL.h"

struct Camera
{
private:
	int veiwXpos;
	int veiwYpos;
public:
	int veiwWidth;
	int veiwHeight;

	int GetCamXpos(){ return veiwXpos; }
	int GetCamYpos(){ return veiwYpos; }


	SDL_Rect GetCameraRelativePos(SDL_Rect *absolutePos) {
		SDL_Rect returnPos;
		//position of rect relative to the camera
		returnPos.x = absolutePos->x - veiwXpos;
		returnPos.y = absolutePos->y - veiwYpos;

		return returnPos;
	}

	void LockCamPosTo(SDL_Rect& absoulutePos) {
		//lock the camera to a position
		//camera will keep the focus in the center of the screen
		veiwXpos = absoulutePos.x - (veiwWidth / 2);
		veiwYpos = absoulutePos.y - (veiwHeight / 2);
	}
};
