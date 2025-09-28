#include "EndSreen.h"
#include "Button.h"

int EndSreen::LoadSprites()
{
	gBackground = IMG_Load("Dead.PNG");
	if (gBackground == NULL) {
		printf("Couldn't load menu.JPG, error: %s", IMG_GetError());
		return 1;
	}
	VictorSound = Mix_LoadMUS("fail.MP3");
	if (VictorSound == NULL) {
		printf("Couldn't load Victory.MP3, error: %s", Mix_GetError());
		return 1;
	}

	return 0;

}

int EndSreen::Update(SDL_Surface*& gScreenSurface, SDL_Window*& gWindow)
{
	bool IsRunning = true;
	SDL_Event e;

	Mix_PlayMusic(VictorSound, 0);// play victory music

	while (IsRunning)
	{
		//create buttons
		Button PlayButton = Button(500, 510, 81, 218, "goMenu.PNG", "clickbutton.MP3");
		Button QuitButton = Button(500, 623, 81, 218, "quit.PNG", "clickbutton.MP3");

		//draw background
		SDL_BlitSurface(gBackground, NULL, gScreenSurface, NULL);
		//draw play button
		PlayButton.DrawButton(gScreenSurface);
		//draw quit button
		QuitButton.DrawButton(gScreenSurface);

		while (SDL_PollEvent(&e)) {
			//if the player wants to quit then exit the game. 
			if (e.type == SDL_QUIT) {
				return 1;//retuning 1 stops the program
			}
			if (QuitButton.HasClickedButton(e) == true) {
				return 1;//retuning 1 stops the program
			}
			if (PlayButton.HasClickedButton(e) == true) {
				IsRunning = false;//stop the menu loop but dont quit the program
			}
		}

		//update the window
		SDL_Delay(50);
		SDL_UpdateWindowSurface(gWindow);
	}
	return 0;
}

int EndSreen::Close()
{
	//deallocate stuff when we are not using it

	SDL_FreeSurface(gBackground);
	gBackground = NULL;

	Mix_FreeMusic(VictorSound);
	VictorSound = NULL;

	return 0;
}