#include <stdio.h>
#include <string>

#include "SDL_image.h"
#include "SDL_mixer.h"
#include "SDL.h"

#pragma once
class Button
{
public:
	SDL_Rect buttonpos;
	SDL_Surface* imageFile = NULL;
	Mix_Music* clickButtonSound = NULL;
	int ButtonWidth;
	int ButtonHeight;

	Button(int x, int y, int h, int w, std::string background, std::string sound);
	~Button();

	void DrawButton(SDL_Surface*& gScreenSurface);
	bool HasClickedButton(SDL_Event& e);
};

