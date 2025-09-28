#include "Menu.h"
#include "Button.h"

int Menu::LoadSprites()
{
	/*
	* Try to load sprites for the menu
	* if they cant be loaded then return 1
	*/
	gBackground = IMG_Load("an-intro-to-roguelikes.PNG");
	if (gBackground == NULL) {
		printf("Couldn't load menu.JPG, error: %s", IMG_GetError());
		return 1;
	}
	Menumusic = Mix_LoadMUS("backgroundMusicMenu.MP3");
	if (Menumusic == NULL) {
		printf("Couldn't load backgroundMusicMenu.MP3, error: %s", Mix_GetError());
		return 1;
	}
	return 0;
}

int Menu::MenuUpdate(SDL_Surface*& gScreenSurface, SDL_Window*& gWindow)
{
	//create buttons
	Button PlayButton = Button(500, 240, 81, 218, "play.PNG", "clickbutton.MP3");
	Button QuitButton = Button(500, 323, 81, 218, "quit.PNG", "clickbutton.MP3");

	bool IsRunning = true;
	SDL_Event e;

	//draw background
	SDL_BlitSurface(gBackground, NULL, gScreenSurface, NULL);
	//draw play button
	PlayButton.DrawButton(gScreenSurface);
	//draw quit button
	QuitButton.DrawButton(gScreenSurface);

	Mix_PlayMusic(Menumusic, -1);//play background music on a loop
	
	while (IsRunning)//Main Menu Loop
	{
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

int Menu::CloseMenu()
{
	//deallocate what we are not using anymore

	SDL_FreeSurface(gBackground);
	gBackground = NULL;

	Mix_FreeMusic(Menumusic);
	Menumusic = NULL;

	return 0;
}
