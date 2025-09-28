#include <string>
#include <time.h>
#include "GamePlay.h"
#include "Projectile.h"
#include "Button.h"

SDL_Surface* loadImage(std::string path) {
	SDL_Surface* returnPointer = IMG_Load(path.c_str());
	if (returnPointer == NULL) {
		printf("Couldn't load \"%s\", error: %s\n", path.c_str(), IMG_GetError());
		return NULL;
	}
	else {
		printf("Succesfully loaded %s\n", path.c_str());
	}

	return returnPointer;
}

Mix_Music* loadMusic(std::string path) {
	Mix_Music* returnPointer = Mix_LoadMUS(path.c_str());
	if (returnPointer == NULL) {
		printf("Couldn't load \"%s\", error: %s\n", path.c_str(), Mix_GetError());
		return NULL;
	}
	else {
		printf("Succesfully loaded %s\n", path.c_str());
	}

	return returnPointer;
}

int GamePlay::LoadSprites()
{
	/*
	* try to load sprites
	* if sprites fail to load then print error massage
	*/

	playerCam.veiwWidth = 1280;
	playerCam.veiwHeight = 720;

	gBackground = loadImage("background.PNG");

	normalFont = TTF_OpenFont("tth_font.ttf", 48);
	if (normalFont == NULL) {
		printf("Unable to open Font %s! SDL Error: %s\n", "tth_font.ttf", TTF_GetError());
		return 1;
	}
	textColor.r = 255;
	textColor.g = 255;
	textColor.b = 0;

	playerKilsMsgPosition.x = 10;
	playerKilsMsgPosition.y = 4;

	playerHealthMsgPosition.x = 900;
	playerHealthMsgPosition.y = 4;

    return 0;
}

int GamePlay::Update(SDL_Surface*& gScreenSurface, SDL_Window*& gWindow)
{
	std::list<Opponent*> allEnemies = std::list<Opponent*>();
	std::list<Opponent*>::iterator allEnemiesIterator = allEnemies.begin();

	std::list<Projectile*> allProjectiles = std::list<Projectile*>();
	std::list<Projectile*>::iterator allProjectilesIterator = allProjectiles.begin();

	std::list<ActorLevel*> PlayerProjectiles = std::list<ActorLevel*>();
	std::list<ActorLevel*>::iterator PlayerProjectilesIterator = PlayerProjectiles.begin();

	Player* player = new Player(20, 20, 200, loadImage("a0(1).BMP"), loadMusic("hurt_player.MP3"));
	//different projectiles the player can have
	ActorLevel a = LVL_3;
	ActorLevel b = LVL_2;
	ActorLevel c = LVL_1;

	int playerFireRate = 5000;
	int playerFireRateMax = 1000;
	int EnemySpawnRate = 7000;
	int EnemySpawnRateMax = 500;

	Mix_Music* optionsSound = loadMusic("Victory.MP3");
	Mix_Music* bulletSpawnSound = loadMusic("spawn_bullet.MP3");

	//player starts of with this projectile
	PlayerProjectiles.push_back(&c);
	
	//draw background
	SDL_BlitSurface(gBackground, NULL, gScreenSurface, NULL);

	SDL_Event e;
	SDL_Rect PlayerTargetPos;
	PlayerTargetPos.x = 0;
	PlayerTargetPos.y = 0;

	//timers
	int EnemyTimer = SDL_GetTicks();
	int ProjectileTimer = SDL_GetTicks();
	//frame rate
	int ticksAtLastFrame = SDL_GetTicks();
	int ticksAtEndFrame = 0;
	int timePerFrame = 1;

	SDL_Rect BackgroundPos;

	int EnemiesKilled = 0;

	srand(SDL_GetTicks());

	bool openOptions = true;

	bool isPlaying = true;
	while (isPlaying) {

		while (SDL_PollEvent(&e)) {
			//if the player wants to quit then exit the game. 
			if (e.type == SDL_QUIT) {
				return 1;//close the game without going to main menu;
			}
			else if (e.type == SDL_KEYDOWN) {
				switch (e.key.keysym.sym) {
				case SDLK_q:
					isPlaying = false;//quits to main menu
					break;
				//Player Inputs
				case SDLK_UP:
					player->tempyVelocity = -player->maxVelocity;
					break;
				case SDLK_DOWN:
					player->tempyVelocity = player->maxVelocity;
					break;
				case SDLK_RIGHT:
					player->tempxVelocity = player->maxVelocity;
					break;
				case SDLK_LEFT:
					player->tempxVelocity = -player->maxVelocity;
					break;
				default:
					break;
				}
			}
			else if (e.type == SDL_KEYUP) {
				switch (e.key.keysym.sym) {
				case SDLK_UP:
					player->tempyVelocity = 0;
					break;
				case SDLK_DOWN:
					player->tempyVelocity = 0;
					break;
				case SDLK_RIGHT:
					player->tempxVelocity = 0;
					break;
				case SDLK_LEFT:
					player->tempxVelocity = 0;
					break;
				default:
					break;
				}
			}
		}

		//chose power ups menu
		//only active when player levels up
		if (openOptions) {
			//create buttons
			Button* lvl1 = new Button(500, 157, 81, 218, "lvl1_button.PNG", "clickbutton.MP3");
			Button* lvl2 = new Button(500, 240, 81, 218, "lvl2_button.PNG", "clickbutton.MP3");
			Button* lvl3 = new Button(500, 323, 81, 218, "lvl3_button.PNG", "clickbutton.MP3");
			Button* fireRate = new Button(500, 406, 81, 218, "fireRate_button.PNG", "clickbutton.MP3");

			//draw buttons
			lvl1->DrawButton(gScreenSurface);
			lvl2->DrawButton(gScreenSurface);
			lvl3->DrawButton(gScreenSurface);
			fireRate->DrawButton(gScreenSurface);

			while (openOptions)
			{
				while (SDL_PollEvent(&e)) {
					//if the player wants to quit then exit the game. 
					if (e.type == SDL_QUIT) {
						return 1;//close the game without going to main menu;
					}
					else if (e.type == SDL_KEYDOWN) {
						switch (e.key.keysym.sym) {
						case SDLK_q:
							isPlaying = false;//quits to main menu
							openOptions = false;
							break;
						}
					}
					else if (lvl1->HasClickedButton(e) == true) {
						openOptions = false;
						PlayerProjectiles.push_back(&c);
					}
					else if (lvl2->HasClickedButton(e) == true) {
						openOptions = false;
						PlayerProjectiles.push_back(&b);
					}
					else if (lvl3->HasClickedButton(e) == true) {
						openOptions = false;
						PlayerProjectiles.push_back(&a);
					}
					else if (fireRate->HasClickedButton(e) == true) {
						openOptions = false;
						playerFireRate -= 500;
						if (playerFireRate < playerFireRateMax) {
							playerFireRate = playerFireRateMax;
						}
					}
				}

				//update the window
				SDL_Delay(50);
				SDL_UpdateWindowSurface(gWindow);

				ticksAtEndFrame = SDL_GetTicks();
				timePerFrame = ticksAtEndFrame - ticksAtLastFrame;
				ticksAtLastFrame = ticksAtEndFrame;
			}
			//if menu is closing then draw background over buttons
			SDL_BlitSurface(gBackground, &lvl1->buttonpos, gScreenSurface, &lvl1->buttonpos);
			SDL_BlitSurface(gBackground, &lvl2->buttonpos, gScreenSurface, &lvl2->buttonpos);
			SDL_BlitSurface(gBackground, &lvl3->buttonpos, gScreenSurface, &lvl3->buttonpos);
			SDL_BlitSurface(gBackground, &fireRate->buttonpos, gScreenSurface, &fireRate->buttonpos);
			//releas buttons from memory
			delete lvl1;
			delete lvl2;
			delete lvl3;
			delete fireRate;
		}

		//Spawn More Opponets
		int seconds_since_SpawnEnemy = SDL_GetTicks() - EnemyTimer;
		ActorLevel Enemylevel = static_cast<ActorLevel>(rand() % Last);
		if (seconds_since_SpawnEnemy > EnemySpawnRate) { //spawn enemy if correct amount of seconds have eleapsed
			//spawn a new enemy
			allEnemies.push_back(new Opponent(500, 500, 60, Enemylevel, loadImage("enemy.PNG"), loadMusic("boom.MP3")));
			EnemyTimer = SDL_GetTicks();
		}
		//spawn Projectiles
		int seconds_since_SpawnProjectile = SDL_GetTicks() - ProjectileTimer;
		if (seconds_since_SpawnProjectile > playerFireRate) { //spawn projectile if correct amount of seconds have eleapsed
			for (PlayerProjectilesIterator = PlayerProjectiles.begin(); PlayerProjectilesIterator != PlayerProjectiles.end(); PlayerProjectilesIterator++) {
				allProjectiles.push_back(new Projectile(player->position.x, player->position.y, 50, **PlayerProjectilesIterator, loadImage("projectile.PNG")));
			}
			ProjectileTimer = SDL_GetTicks();
			Mix_PlayMusic(bulletSpawnSound, 0);
		}

		//Calculate player Target Position
		PlayerTargetPos.x = player->tempxVelocity + player->position.x;
		PlayerTargetPos.y = player->tempyVelocity + player->position.y;


		//move cam
		playerCam.LockCamPosTo(player->position);
		//draw background
		//tile the background
		//centre
		BackgroundPos.x = playerCam.GetCamXpos() - (playerCam.GetCamXpos() * 2);
		BackgroundPos.y = playerCam.GetCamYpos() - (playerCam.GetCamYpos() * 2);
		SDL_BlitSurface(gBackground, NULL, gScreenSurface, &BackgroundPos);
		//right
		BackgroundPos.x = playerCam.GetCamXpos() - (playerCam.GetCamXpos() * 2) + playerCam.veiwWidth;
		BackgroundPos.y = playerCam.GetCamYpos() - (playerCam.GetCamYpos() * 2);
		SDL_BlitSurface(gBackground, NULL, gScreenSurface, &BackgroundPos);
		//left
		BackgroundPos.x = playerCam.GetCamXpos() - (playerCam.GetCamXpos() * 2) - playerCam.veiwWidth;
		BackgroundPos.y = playerCam.GetCamYpos() - (playerCam.GetCamYpos() * 2);
		SDL_BlitSurface(gBackground, NULL, gScreenSurface, &BackgroundPos);
		//up
		BackgroundPos.x = playerCam.GetCamXpos() - (playerCam.GetCamXpos() * 2);
		BackgroundPos.y = playerCam.GetCamYpos() - (playerCam.GetCamYpos() * 2) - playerCam.veiwHeight;
		SDL_BlitSurface(gBackground, NULL, gScreenSurface, &BackgroundPos);
		//down
		BackgroundPos.x = playerCam.GetCamXpos() - (playerCam.GetCamXpos() * 2);
		BackgroundPos.y = playerCam.GetCamYpos() - (playerCam.GetCamYpos() * 2) + playerCam.veiwHeight;
		SDL_BlitSurface(gBackground, NULL, gScreenSurface, &BackgroundPos);
		//up left
		BackgroundPos.x = playerCam.GetCamXpos() - (playerCam.GetCamXpos() * 2) - playerCam.veiwWidth;
		BackgroundPos.y = playerCam.GetCamYpos() - (playerCam.GetCamYpos() * 2) - playerCam.veiwHeight;
		SDL_BlitSurface(gBackground, NULL, gScreenSurface, &BackgroundPos);
		//Down left
		BackgroundPos.x = playerCam.GetCamXpos() - (playerCam.GetCamXpos() * 2) - playerCam.veiwWidth;
		BackgroundPos.y = playerCam.GetCamYpos() - (playerCam.GetCamYpos() * 2) + playerCam.veiwHeight;
		SDL_BlitSurface(gBackground, NULL, gScreenSurface, &BackgroundPos);
		//up right
		BackgroundPos.x = playerCam.GetCamXpos() - (playerCam.GetCamXpos() * 2) + playerCam.veiwWidth;
		BackgroundPos.y = playerCam.GetCamYpos() - (playerCam.GetCamYpos() * 2) - playerCam.veiwHeight;
		SDL_BlitSurface(gBackground, NULL, gScreenSurface, &BackgroundPos);
		//down right
		BackgroundPos.x = playerCam.GetCamXpos() - (playerCam.GetCamXpos() * 2) + playerCam.veiwWidth;
		BackgroundPos.y = playerCam.GetCamYpos() - (playerCam.GetCamYpos() * 2) + playerCam.veiwHeight;
		SDL_BlitSurface(gBackground, NULL, gScreenSurface, &BackgroundPos);


		//move player
		player->move(PlayerTargetPos.x, PlayerTargetPos.y, timePerFrame);
		// move Opponents
		for (allEnemiesIterator = allEnemies.begin(); allEnemiesIterator != allEnemies.end(); allEnemiesIterator++) {

			(*allEnemiesIterator)->move(player->position.x, player->position.y, timePerFrame);
		}
		//move Projectiles
		for (allProjectilesIterator = allProjectiles.begin(); allProjectilesIterator != allProjectiles.end(); allProjectilesIterator++) {
			SDL_Rect Target = (*allProjectilesIterator)->GetDircetion();

			(*allProjectilesIterator)->move(Target.x, Target.y, timePerFrame);
		}


		//collison with opponent and player
		for (allEnemiesIterator = allEnemies.begin(); allEnemiesIterator != allEnemies.end(); allEnemiesIterator++) {

			int seconds_since_PlayerDamaged = SDL_GetTicks() - (*allEnemiesIterator)->PlayerDamageTimer;
			// check if there is collision with element in the list
			if (SDL_HasIntersection(&player->position, &((*allEnemiesIterator)->position))) {
				//timer is used to control the speed that the enemies can damage the player
				if (seconds_since_PlayerDamaged > 1000) { //damage player if enough seconds have passed 
					player->onOverlap();
					(*allEnemiesIterator)->PlayerDamageTimer = SDL_GetTicks();
				}
			}
		}
		//collison with opponent and projectile
		for (allEnemiesIterator = allEnemies.begin(); allEnemiesIterator != allEnemies.end(); allEnemiesIterator++) {
			for (allProjectilesIterator = allProjectiles.begin(); allProjectilesIterator != allProjectiles.end(); allProjectilesIterator++) {
				if (SDL_HasIntersection(&((*allEnemiesIterator)->position), &((*allProjectilesIterator)->position))){
					//check the lvl of the enemy and deal appropriate damage
					switch ((*allProjectilesIterator)->level)
					{
					case LVL_1:
						(*allEnemiesIterator)->onOverlap(15);//10 damage to the enemy
						break;
					case LVL_2:
						(*allEnemiesIterator)->onOverlap(30);//30 damage to the enemy
						break;
					case LVL_3:
						(*allEnemiesIterator)->onOverlap(50);//50 damage to the enemy
						break;
					}
					//signal projectile that have been hit
					(*allProjectilesIterator)->onOverlap();
				}
			}
		}

		//draw player 
		//get position relative to the camera
		SDL_Rect PlayerPoss = playerCam.GetCameraRelativePos(&player->position);
		SDL_BlitSurface(player->gImage, NULL, gScreenSurface, &PlayerPoss);
		// Draw opponents
		for (allEnemiesIterator = allEnemies.begin(); allEnemiesIterator != allEnemies.end(); allEnemiesIterator++) {
			//get position relative to the camera
			SDL_Rect EnemyPos = playerCam.GetCameraRelativePos(&((*allEnemiesIterator)->position));
			SDL_BlitSurface((*allEnemiesIterator)->gImage, NULL, gScreenSurface, &EnemyPos);
		}
		//Draw Projectiles
		for (allProjectilesIterator = allProjectiles.begin(); allProjectilesIterator != allProjectiles.end(); allProjectilesIterator++) {
			//get position relative to the camera
			SDL_Rect Projectilepos = playerCam.GetCameraRelativePos(&((*allProjectilesIterator)->position));
			SDL_BlitSurface((*allProjectilesIterator)->gImage, NULL, gScreenSurface, &Projectilepos);
		}

		//check if player is still alive
		if (!player->isAlive()) {
			isPlaying = false;
			return 2;
		}
		//check if projectiles are still active
		for (allProjectilesIterator = allProjectiles.begin(); allProjectilesIterator != allProjectiles.end();) {

			std::list<Projectile*>::iterator eraseIterator = allProjectiles.end();

			if (!(*allProjectilesIterator)->isAlive()) {

				// store element to delete, increment
				// loop iterator, then erase element to delete
				eraseIterator = allProjectilesIterator;
				allProjectilesIterator++;
				allProjectiles.erase(eraseIterator);
			}
			else {
				// if still alive, just increment loop iteratur
				allProjectilesIterator++;
			}
		}
		//check if enemies are still alive
		for (allEnemiesIterator = allEnemies.begin(); allEnemiesIterator != allEnemies.end();) {

			std::list<Opponent*>::iterator eraseIterator = allEnemies.end();

			if (!(*allEnemiesIterator)->isAlive()) {

				//add xp to the player depending on the enemy lvl
				switch ((*allEnemiesIterator)->lvl)
				{
				case LVL_1:
					player->xp += 0.05;//increas xp
					break;
				case LVL_2:
					player->xp += 0.10;//increas xp
					break;
				case LVL_3:
					player->xp += 0.25;//increas xp
					break;
				}
				//add to kill count
				EnemiesKilled++;

				// store element to delete, increment
				// loop iterator, then erase element to delete
				eraseIterator = allEnemiesIterator;
				allEnemiesIterator++;
				allEnemies.erase(eraseIterator);
			}
			else {
				// if no collision, just increment loop iteratur
				allEnemiesIterator++;
			}
		}
		//draw background over last msg
		SDL_BlitSurface(gBackground, &playerKilsMsgPosition, gScreenSurface, &playerKilsMsgPosition);
		SDL_BlitSurface(gBackground, &playerHealthMsgPosition, gScreenSurface, &playerHealthMsgPosition);
		//Display player Kills
		std::string msg = "Kills: " + std::to_string(EnemiesKilled);
		std::string msg2 = "Health: " + std::to_string(player->hp);
		//relase the memory from the last msg then make a new msg
		SDL_FreeSurface(playerKilsMsg);
		playerKilsMsg = TTF_RenderText_Solid(normalFont, msg.c_str(), textColor);
		SDL_FreeSurface(playerHealthMsg);
		playerHealthMsg = TTF_RenderText_Solid(normalFont, msg2.c_str(), textColor);
		//draw msg
		SDL_BlitSurface(playerKilsMsg, NULL, gScreenSurface, &playerKilsMsgPosition);
		SDL_BlitSurface(playerHealthMsg, NULL, gScreenSurface, &playerHealthMsgPosition);

		//level up player
		if (player->xp >= 1) {
			player->xp = 0;
			player->level += 1;
			EnemySpawnRate -= 500;
			if (EnemySpawnRate < EnemySpawnRateMax) {
				EnemySpawnRate = EnemySpawnRateMax;
			}
			openOptions = true;
			Mix_PlayMusic(optionsSound, 0);
		}


		//update the window
		SDL_Delay(50);
		SDL_UpdateWindowSurface(gWindow);

		ticksAtEndFrame = SDL_GetTicks();
		timePerFrame = ticksAtEndFrame - ticksAtLastFrame;
		ticksAtLastFrame = ticksAtEndFrame;

	}

	delete player;

	Mix_FreeMusic(optionsSound);
	optionsSound = NULL;

	Mix_FreeMusic(bulletSpawnSound);
	bulletSpawnSound = NULL;

    return 0;
}

int GamePlay::Close()
{
	SDL_FreeSurface(gBackground);
	gBackground = NULL;
	SDL_FreeSurface(playerKilsMsg);
	playerKilsMsg = NULL;
	SDL_FreeSurface(playerHealthMsg);
	playerHealthMsg = NULL;
	TTF_CloseFont(normalFont);
	normalFont = NULL;
    return 0;
}
