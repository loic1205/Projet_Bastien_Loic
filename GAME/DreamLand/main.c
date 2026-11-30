#include "tools.h"
#include "player.h"
#include "map.h"
#include "pnj.h"
#include "menu.h"
#include "music.h"
#include "items.h"
#include "mob.h"


int main()
{
	//////////////////////////
	//		  Inits 		//
	//////////////////////////
	extern sfSprite* spPortal;
	extern sfRectangleShape* hb_portalRect;
	sfVideoMode mode = { WIDTH_WINDOW_GAME / 2, HEIGHT_WINDOW_GAME / 2, 32 }; // fenêtre de jeu 
	sfRenderWindow* window = sfRenderWindow_create(mode, "CSFML Window", sfResize | sfClose, sfWindowed, NULL);
	sfEvent event;
	sfRectangleShape* blackRectMinimap = sfRectangleShape_create();
	sfRectangleShape_setFillColor(blackRectMinimap, sfBlack);
	sfRectangleShape_setSize(blackRectMinimap, (sfVector2f) { WIDTH_WINDOW_GAME, HEIGHT_WINDOW_GAME });
	posEditorView = (sfVector2f){ (MAP_WIDTH * TILE_SIZE) / 2, (MAP_HEIGHT * TILE_SIZE) / 2 };
	sfxSound = true;
	musicSound = true;
	debugMode = false; // true affiche les hitbox
	state = MENU;


	initTools();
	initPlayer();
	initMap();
	initPNJ();
	initMenu();
	initMusic();
	initsItems();
	initsMob();



	//////////////////////////
	//		   View			//
	//////////////////////////

	editorView = sfView_createFromRect((sfFloatRect) { 0.0f, 0.0f, MAP_WIDTH* TILE_SIZE, MAP_HEIGHT* TILE_SIZE });

	// fond noir pour la minimap
	sfRectangleShape* Minimap_bg = sfRectangleShape_create();
	sfRectangleShape_setFillColor(Minimap_bg, sfBlack);

	sfView* viewMinimap = sfView_createFromRect((sfFloatRect) { 0.0f, 0.0f, MAP_WIDTH* TILE_SIZE, MAP_HEIGHT* TILE_SIZE });
	sfVector2f posViewMinimap = { 0.f, 0.f };
	sfView_setViewport(viewMinimap, (sfFloatRect) { 0.75f, 0.0f, 0.25f, 0.25f });



	sfView* view = sfView_createFromRect((sfFloatRect) { HEIGHT_WINDOW_GAME / 2, WIDTH_WINDOW_GAME / 2, 100.f, 50.f });
	sfView_zoom(view, 3.2f);
	float clock = 0.0f;
	int i = 0;
	//////////////////////////
	//      Game Loop		//
	//////////////////////////
	while (sfRenderWindow_isOpen(window))
	{
		restartClock();
		clock += getDeltaTime();
		// Dimensions de la map
		sfVector2f mapSize = { MAP_WIDTH * TILE_SIZE, MAP_HEIGHT * TILE_SIZE };

		while (sfRenderWindow_pollEvent(window, &event))
		{
			if (event.type == sfEvtClosed)
				sfRenderWindow_close(window);
		}
		if ((state == GAME || state == EDITOR) && sfKeyboard_isScancodePressed(sfScanEscape))
			state = PAUSE_MENU;


		//////////////////////////
		//		  Update		//
		//////////////////////////





		if (reset)
		{
			initTools();
			initPlayer();
			initMap();
			initPNJ();
			initMenu();
			initMusic();
			initsItems();
			initsMob();
			reset = false;
		}

		if (clock >= 0.2f && sfKeyboard_isScancodePressed(sfScanR) && player_Gmode)
		{
			keys[i].hasItem = true;
			clock = 0.0f;
			i++;
		}



		updateMap(window);
		if (state == GAME)
		{
			if (!player_Gmode)
				updateMob();

			updatePlayer();
		}
		if (!player_Gmode)
			updatePNJ();
		updateMusic();
		updateItems();

		if (state == MENU || state == DEATH)
			updateMenu(window);

		if (state == SETTINGS)
			updateSettings(window);

		if (state == PAUSE_MENU)
			updatePauseMenu(window);



		//////////////////////////
		//		  Display		//
		//////////////////////////

		sfRenderWindow_clear(window, sfBlack);
		if (state == GAME)
		{
			/////////////////////////////////////////////////////
			////                                             ////
			////      GESTION DE LA VUE SUR LE JOUEUR        ////
			////                                             ////
			/////////////////////////////////////////////////////

			// Récupération de la position du joueur
			posView = (sfVector2f){ position.x + irectPlayer.size.x / 2.0f, position.y + irectPlayer.size.y / 2.0f };

			// Récupération de la taille de la vue
			sfVector2f viewSize = sfView_getSize(view);

			// Calcul des limites de la caméra 
			float halfWidth = viewSize.x / 2.0f; // on attribut a cette variable la moitié de la taille de la vue en largeur
			float halfHeight = viewSize.y / 2.0f; // on attribut a cette variable la moitié de la taille de la vue en longueur

			// Limite gauche et droite
			if (viewSize.x >= mapSize.x) // vérifie si la map est plus petite que la vue (on l'affiche au centre)
				posView.x = mapSize.x / 2.0f;
			else
			{
				if (posView.x < halfWidth) // si le joueur est trop proche du bord gauche on arrête la caméra a la moitié de la taille de la vue pour pas dépasser
					posView.x = halfWidth;

				if (posView.x > mapSize.x - halfWidth) // pareil pour la droite
					posView.x = mapSize.x - halfWidth;
			}

			// Limite haut et bas
			if (viewSize.y >= mapSize.y) // idem pour la map trop petite en hauteur (on la met au centre)
				posView.y = mapSize.y / 2.0f;
			else
			{
				if (posView.y < halfHeight) // la limite en haut
					posView.y = halfHeight;

				if (posView.y > mapSize.y - halfHeight) // la limite en bas
					posView.y = mapSize.y - halfHeight;
			}

			// Mise à jour de la caméra
			sfView_setCenter(view, posView);

			//View player
			sfView_setCenter(view, posView);
			sfRenderWindow_setView(window, view);
			displayMap(window);

			for (int i = 0; i < 4; i++)
				sfRenderWindow_drawSprite(window, rituel[i].sprite, NULL);

			displayMob(window);
			if (position.y > posGate.y)
			{
				sfRenderWindow_drawSprite(window, spPortal, NULL);
				if (showNoEndText)
				{
					sfRenderWindow_drawText(window, textNoEnd, NULL);
				}
				if (debugMode)
					sfRenderWindow_drawRectangleShape(window, hb_portalRect, NULL);

				if (position.y > positionPNJ.y)
				{
					displayPNJ(window);
					displayPlayer(window);
				}
				else
				{
					displayPlayer(window);
					displayPNJ(window);
				}
			}
			else
			{
				if (position.y > positionPNJ.y)
				{
					displayPNJ(window);
					displayPlayer(window);
				}
				else
				{
					displayPlayer(window);
					displayPNJ(window);
				}

				sfRenderWindow_drawSprite(window, spPortal, NULL);
				if (debugMode)
					sfRenderWindow_drawRectangleShape(window, hb_portalRect, NULL);
			}




			displayItems(window);

			//View minimap
			sfView_setCenter(view, posViewMinimap);

			sfRenderWindow_setView(window, viewMinimap);
			sfRenderWindow_drawRectangleShape(window, blackRectMinimap, NULL);
			sfRenderWindow_drawRectangleShape(window, Minimap_bg, NULL);
			displayMap(window);
			displayPlayer(window);
		}
		if (state == EDITOR)
		{
			//View editor
			sfView_setCenter(editorView, posEditorView);
			sfRenderWindow_setView(window, editorView);
			displayMap(window);
			for (int i = 0; i < 4; i++)
				sfRenderWindow_drawSprite(window, rituel[i].sprite, NULL);
			sfRenderWindow_drawSprite(window, spPortal, NULL);
		}
		if (state == MENU || state == SETTINGS || state == PAUSE_MENU || state == DEATH)
		{
			sfRenderWindow_setView(window, sfRenderWindow_getDefaultView(window));



			displayBackground(window);
			displayMenu(window);
		}
		if (state == END)
		{
			sfRenderWindow_setView(window, sfRenderWindow_getDefaultView(window));
			displayEnd(window);
		}

		if (state == DEATH)
		{
			sfRenderWindow_setView(window, sfRenderWindow_getDefaultView(window));
			displayDeathScreen(window);
		}


		sfRenderWindow_display(window);
	}


	for (int i = 0; i < 4; i++)
		printf("rituel:%d  x:%d y:%d\n", i, sfSprite_getPosition(rituel[i].sprite).x, sfSprite_getPosition(rituel[i].sprite).y);

	printf("portail  x:%d y:%d\n", sfSprite_getPosition(spPortal).x, sfSprite_getPosition(spPortal).y);

	//////////////////////////
	//		   Save		    //
	//////////////////////////

	saveMap();
	saveMapBin();

	return 0;
}