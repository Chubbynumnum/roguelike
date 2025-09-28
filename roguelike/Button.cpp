#include "Button.h"

void Button::DrawButton(SDL_Surface*& gScreenSurface)
{
	SDL_BlitSurface(imageFile, NULL, gScreenSurface, &buttonpos);
}

bool Button::HasClickedButton(SDL_Event& e)
{
	if (e.type == SDL_MOUSEBUTTONUP) {
		switch (e.button.button) {
		case SDL_BUTTON_LEFT://if left mouse button
			//check if mouse x an y values are within the border of a button
			//play button
			if (e.button.x > buttonpos.x && e.button.x < buttonpos.x + ButtonWidth) {
				if (e.button.y > buttonpos.y && e.button.y < buttonpos.y + ButtonHeight) {
					Mix_PlayMusic(clickButtonSound, 0);//play sound
					return true;
				}
			}
		}
	}
	
	return false;
}

Button::Button(int x, int y, int h, int w, std::string background, std::string sound)
{
	buttonpos.x = x;
	buttonpos.y = y;
	ButtonHeight = h;
	ButtonWidth = w;

	imageFile = IMG_Load(background.c_str());
	if (imageFile == NULL) {
		printf("Couldn't load %s, error: %s", background.c_str(), IMG_GetError());
	}

	clickButtonSound = Mix_LoadMUS(sound.c_str());
	if (clickButtonSound == NULL) {
		printf("Couldn't load %s, error: %s", sound.c_str(), Mix_GetError());
	}
}

Button::~Button()
{
	SDL_FreeSurface(imageFile);
	imageFile = NULL;

	Mix_FreeMusic(clickButtonSound);
	clickButtonSound = NULL;
}
