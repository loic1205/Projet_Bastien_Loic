#include "player.h"
#include "map.h"

sfTexture* texPlayer;
sfTexture* texPlayer_fly;
sfTexture* texPlayer_idle;
sfTexture* texPlayer_hurt;
sfTexture* texPlayer_death;
sfTexture* texPlayer_attack;


float animtime = 0.0f;
float keyTime = 0.0f;
int frameX = 0;
int frameY = 0;
int animLenght = 0;

sfIntRect irectPlayer = { 0,0,64,64 }; // rectangle du sprite du joueur
sfRectangleShape* hbPlayerRect;

bool hasMoved = false;
bool player_attack = false;

sfVector2f velocity = { 80.0f,80.0f };

extern sfVector2f posView;
extern sfVector2f positionPNJ;
extern sfVector2f posGate;

sfRectangleShape* hb_attackPlayer;

sfSoundBuffer* playerAttackBuffer; // initialise le son de l'attaque du joueur
sfSound* playerAttack_sfx;

void initPlayer()
{
	position = (sfVector2f){ 50.0f, 50.0f };
	hb_Player = (sfFloatRect){ position.x + 25.0f,position.y + 37.5f,12.5f,10.0f };
	hbPlayerRect = sfRectangleShape_create();
	sfRectangleShape_setFillColor(hbPlayerRect, sfTransparent);
	sfRectangleShape_setOutlineColor(hbPlayerRect, sfRed);
	sfRectangleShape_setOutlineThickness(hbPlayerRect, 0.5f);

	sfVector2f posAttackPlayer = position;
	irectPlayerAttack = (sfFloatRect){posAttackPlayer.x,posAttackPlayer.y,30.0f,30.0f }; // position + taille hb_attackPlayer
	hb_attackPlayer = sfRectangleShape_create();
	sfRectangleShape_setSize(hb_attackPlayer, irectPlayerAttack.size); // taille hitbox attack
	sfRectangleShape_setFillColor(hb_attackPlayer, sfTransparent);
	sfRectangleShape_setOutlineColor(hb_attackPlayer, sfRed);
	sfRectangleShape_setOutlineThickness(hb_attackPlayer, 0.5f);
	playerAttackBuffer = sfSoundBuffer_createFromFile(SOUND_PATH"SFX/player_attack.mp3"); // initialise le son de l'attaque du joueur
	playerAttack_sfx = sfSound_create(playerAttackBuffer);
	sfSound_setVolume(playerAttack_sfx, 5.0f);


	player_Gmode = false;
	// initialisations des textures du joueur
	texPlayer_fly = sfTexture_createFromFile(TEXTURE_PATH"tilesetPlayer/player_fly.png", NULL);
	texPlayer_idle = sfTexture_createFromFile(TEXTURE_PATH"tilesetPlayer/player_idle.png", NULL);
	texPlayer_hurt = sfTexture_createFromFile(TEXTURE_PATH"tilesetPlayer/player_hurt.png", NULL);
	texPlayer_death = sfTexture_createFromFile(TEXTURE_PATH"tilesetPlayer/player_death.png", NULL);
	texPlayer_attack = sfTexture_createFromFile(TEXTURE_PATH"tilesetPlayer/player_attack.png", NULL);

	texPlayer = sfTexture_createFromFile(TEXTURE_PATH"tilesetPlayer/player_walk.png", NULL);
	spPlayer = sfSprite_create(texPlayer);
	sfSprite_setTextureRect(spPlayer, irectPlayer);
}

void updatePlayer()
{
	if (state == PAUSE_MENU)
	{
		animtime = 0.0f;
		keyTime = 0.0f;
	}
	if (state == GAME)
	{
		animtime += getDeltaTime();
		keyTime += getDeltaTime();

		// place le joueur sur la map (sprite du joueur, position du joueur)
		sfSprite_setPosition(spPlayer, position);



		sfRectangleShape_setPosition(hbPlayerRect, hb_Player.position);
		sfRectangleShape_setSize(hbPlayerRect, hb_Player.size);


		/////////////////////////////////////////////////////
		////                                             ////
		////             GESTION DU GOD_MODE             ////
		////                                             ////
		/////////////////////////////////////////////////////

		hasMoved = false;
		sfFloatRect playerfrect = hb_Player; // récupère les dimensions du sprite du joueur avec ses coordonnées

		// mod de débug (impact les collisions, la hitbox et la vitesse du joueur
		if (sfKeyboard_isScancodePressed(sfScanSpace) && sfKeyboard_isScancodePressed(sfScanLControl) && keyTime > 0.2f && !player_Gmode)
		{
			player_Gmode = true;
			velocity = (sfVector2f){ 300.0f, 300.0f };
			sfSprite_setTexture(spPlayer, texPlayer_fly, NULL);
			keyTime = 0.0f;
		}
		// enlever le mod débug ( reset les variables impactées par le Gmode )
		if (sfKeyboard_isScancodePressed(sfScanSpace) && sfKeyboard_isScancodePressed(sfScanLControl) && keyTime > 0.2f && player_Gmode)
		{
			player_Gmode = false;
			hb_Player = (sfFloatRect){ position.x + 25.0f,position.y + 37.5f,12.5f,10.0f };
			velocity = (sfVector2f){ 80.0f,80.0f };
			sfSprite_setTexture(spPlayer, texPlayer, NULL);
			keyTime = 0.0f;
		}

		/////////////////////////////////////////////////////
		////                                             ////
		////      GESTION DES DEPLACEMENT DU JOUEUR      ////
		////                                             ////
		/////////////////////////////////////////////////////

		// déplacement vers le haut
		hasMoved = false;

		if (sfKeyboard_isScancodePressed(sfScanW) && position.y > 0 && !player_attack && !isTalking && !collisionPlayer_Sprite(hb_Player, hb_pnj, HAUT, velocity) && !collisionPlayer_Sprite(hb_Player, hb_portal, HAUT, velocity))
		{
			if (!collisionMapPlayer(playerfrect, HAUT, velocity))
			{
				position.y -= velocity.y * getDeltaTime();
				if(!player_Gmode) 
					hb_Player.position.y -= velocity.y * getDeltaTime();
				if (posView.y > 80 && posView.y >= position.y)
					posView.y -= velocity.y * getDeltaTime();
			}
			frameY = HAUT;
			hasMoved = true;
			// position de la hitbox d'attaque
			sfVector2f posAttackPlayer = position;
			posAttackPlayer.x += 16.5f;
			sfRectangleShape_setPosition(hb_attackPlayer, posAttackPlayer);
		}


		// déplacement vers le bas

		if (sfKeyboard_isScancodePressed(sfScanS) && position.y < (HEIGHT_WINDOW_GAME - irectPlayer.size.y) && !player_attack && !isTalking && !collisionPlayer_Sprite(hb_Player, hb_pnj, BAS, velocity) && !collisionPlayer_Sprite(hb_Player, hb_portal, BAS, velocity))
		{
			if (!collisionMapPlayer(playerfrect, BAS, velocity))
			{
				position.y += velocity.y * getDeltaTime();
				if (!player_Gmode) 
					hb_Player.position.y += velocity.y * getDeltaTime();
				if (posView.y < HEIGHT_WINDOW_GAME - 80 && posView.y <= position.y)
					posView.y += velocity.y * getDeltaTime();
			}
			frameY = BAS;
			hasMoved = true;
			// position de la hitbox d'attaque
			sfVector2f posAttackPlayer = position;
			posAttackPlayer.x += 16.5f;
			posAttackPlayer.y += 36.5f;
			sfRectangleShape_setPosition(hb_attackPlayer, posAttackPlayer);
		}


		// déplacement vers la gauche

		if (sfKeyboard_isScancodePressed(sfScanA) && position.x > 0 && !player_attack && !isTalking && !collisionPlayer_Sprite(hb_Player, hb_pnj, GAUCHE, velocity) && !collisionPlayer_Sprite(hb_Player, hb_portal, GAUCHE, velocity))
		{
			if (!collisionMapPlayer(playerfrect, GAUCHE, velocity))
			{
				position.x -= velocity.x * getDeltaTime();
				if (!player_Gmode) 
					hb_Player.position.x -= velocity.x * getDeltaTime();
				if (posView.x > 160 && posView.x >= position.x)
					posView.x -= velocity.x * getDeltaTime();
			}
			frameY = GAUCHE;
			hasMoved = true;
			// position de la hitbox d'attaque
			sfVector2f posAttackPlayer = position;
			posAttackPlayer.y += 17.5f;
			sfRectangleShape_setPosition(hb_attackPlayer, posAttackPlayer);
		}


		// déplacement vers la droite

		if (sfKeyboard_isScancodePressed(sfScanD) && position.x < (WIDTH_WINDOW_GAME - irectPlayer.size.x) && !player_attack && !isTalking && !collisionPlayer_Sprite(hb_Player, hb_pnj, DROITE, velocity) && !collisionPlayer_Sprite(hb_Player, hb_portal, DROITE, velocity))
		{
			if (!collisionMapPlayer(playerfrect, DROITE, velocity))
			{
				position.x += velocity.x * getDeltaTime();
				if (!player_Gmode) 
					hb_Player.position.x += velocity.x * getDeltaTime();
				if (posView.x < WIDTH_WINDOW_GAME - 160 && posView.x <= position.x)
					posView.x += velocity.x * getDeltaTime();
			}
			frameY = DROITE;
			hasMoved = true;
			// position de la hitbox d'attaque
			sfVector2f posAttackPlayer = position;
			posAttackPlayer.x += 33.0f;
			posAttackPlayer.y += 17.5f;
			sfRectangleShape_setPosition(hb_attackPlayer, posAttackPlayer);
		}


		// bouton d'attaque
		if (sfMouse_isButtonPressed(sfMouseLeft) && !player_attack && sfSound_getStatus(playerAttack_sfx) != sfPlaying && animtime > 0.09f)
		{
			// initialise irectPlayer dans la boucle d'attaque pour utiliser les collisions
			irectPlayerAttack.position = sfRectangleShape_getPosition(hb_attackPlayer);
			irectPlayerAttack.size = (sfVector2f){ 30.0f, 30.0f };

			frameX = 0;
			player_attack = true; // permet de laisser l'animation d'attaque sans rester appuyez sur le clic droit de la souris
			// test si l'attaque touche le boss
			if (collisionPlayer_Sprite(hb_boss, irectPlayerAttack, HAUT, velocity)
				|| collisionPlayer_Sprite(hb_boss, irectPlayerAttack, BAS, velocity)
				|| collisionPlayer_Sprite(hb_boss, irectPlayerAttack, GAUCHE, velocity)
				|| collisionPlayer_Sprite(hb_boss, irectPlayerAttack, DROITE, velocity))
				bossWasHit = true;
			if (sfSound_getStatus(playerAttack_sfx) != sfPlaying)
				sfSound_play(playerAttack_sfx);
		}


		/////////////////////////////////////////////////////
		////                                             ////
		////      GESTION DE L'ANIMATION DU JOUEUR       ////
		////                                             ////
		/////////////////////////////////////////////////////

		if (player_attack) // animation d'attaque du joueur
		{
			if (animtime > 0.1f)
			{
				frameX++;
				irectPlayer.position.x = frameX * irectPlayer.size.x;
				irectPlayer.position.y = frameY * irectPlayer.size.y;
				sfSprite_setTexture(spPlayer, texPlayer_attack, NULL); // Récupère le spriteSheet de l'animation d'attaque 
				sfSprite_setTextureRect(spPlayer, irectPlayer); // l'applique au rectangle du sprite du joueur
				if (frameX == 11)
				{
					frameX = 0;
					player_attack = false; // arrête l'animation d'attaque une fois celle-ci terminer
				}
				animtime = 0.0f;
			}
		}

		if (animtime > 0.15f && !player_attack) // animation de marche du joueur
		{
			if (!hasMoved) // animation idle si le personnage ne bouge pas 
			{
				frameX++;
				irectPlayer.position.x = frameX * irectPlayer.size.x;
				irectPlayer.position.y = frameY * irectPlayer.size.y;
				sfSprite_setTexture(spPlayer, texPlayer_idle, NULL); // Récupère le spriteSheet de l'animation idle
				sfSprite_setTextureRect(spPlayer, irectPlayer); // l'applique au rectangle du sprite du joueur
				if (frameX > 3)
				{
					frameX = 0;
				}
				animtime = 0.0f;
			}
			else
			{
				frameX++;
				sfSprite_setTexture(spPlayer, texPlayer, NULL);
			}
			if (frameX > 5 && hasMoved) frameX = 0; // animation de marche du joueur

			if (!player_Gmode)
			{
				irectPlayer.position.x = frameX * irectPlayer.size.x;
				irectPlayer.position.y = frameY * irectPlayer.size.y;
				sfSprite_setTextureRect(spPlayer, irectPlayer);
			}
			else
			{
				sfSprite_setTexture(spPlayer, texPlayer_fly, NULL);
				irectPlayer.position.x = frameX * irectPlayer.size.x;
				irectPlayer.position.y = frameY * irectPlayer.size.y;
				sfSprite_setTextureRect(spPlayer, irectPlayer);
			}
			animtime = 0.0f;
		}


		sfSprite_setPosition(spPlayer, position);
		playerfrect = sfSprite_getGlobalBounds(spPlayer);
	}

	if (!player_Gmode && !bossWasHit && (collisionPlayer_Sprite(hb_boss, hb_Player, HAUT, velocity) 
		|| collisionPlayer_Sprite(hb_boss, hb_Player, BAS, velocity) 
		|| collisionPlayer_Sprite(hb_boss, hb_Player, GAUCHE, velocity) 
		|| collisionPlayer_Sprite(hb_boss, hb_Player, DROITE, velocity)))
		state = DEATH;

	

}




void displayPlayer(sfRenderWindow* _window)
{
	sfRenderWindow_drawSprite(_window, spPlayer, NULL);
	if (debugMode)
	{
		sfRenderWindow_drawRectangleShape(_window, hbPlayerRect, NULL);
		sfRenderWindow_drawRectangleShape(_window, hb_attackPlayer, NULL);
	}

	if (state == DEATH)
	{
		displayDeathScreen(_window);
	}
}



void destroyPLayer()
{

}
