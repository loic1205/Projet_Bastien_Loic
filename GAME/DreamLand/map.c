#include "map.h"
#include "items.h"

/////////////////////////////////////////////////////
////                                             ////
////      ATTENTION :                            ////
////      COLLISIONS AVEC LES TILES              ////
////      A CORRIGER, PRENDRE EN COMPTES         ////
////      TOUTES LES TILES                       ////
////                                             ////
/////////////////////////////////////////////////////

// texture map
sfTexture* tileTexture;
sfSprite* tileSprite;
sfIntRect tileRect = { 0, 0, 32, 32 };
extern sfVector2f position;
extern sfVector2f positionPNJ;

// texture rituel
sfTexture* rituelTextureDark;
sfTexture* rituelTextureLight;
size_t compteur=0;

typedef struct Rituel Rituel;
struct Rituel {
	sfSprite* sprite;
	bool isPickedUp;
};
Rituel rituel[4];

//texture portail
sfTexture* texPortal;
sfSprite* spPortal;
sfIntRect irectPortal = {10, 10, 100, 100};
sfVector2f posGate = { 1780.0f, 20.0f };
sfRectangleShape* hb_portalRect;

sfEvent event;

//texture clee
extern KeyItems keys[4];
increment = false;

//texte si le joueur n'a pas toute les clées et essaie de prendre le portail
sfFont* font;
sfText* textNoEnd;
bool showNoEndText;
float timerText;

float keyTimer = 0.0f;

//view
extern sfVector2f posEditorView;
sfView* view; 
float editorZoom = 1.0f;

int map[NB_LAYERS][MAP_HEIGHT][MAP_WIDTH]; 
int currentLayer = 0;
int tileTypeX = 0;
int tileTypeY = 0;


// initialise la map en fichier .txt
void initMap()
{
	// init message portail
	font = sfFont_createFromFile(FONT_PATH"fontMenu.ttf");
	textNoEnd = sfText_create(font);
	sfText_setString(textNoEnd, "Vous avez besoin de toutes les clees pour passer le portail");
	sfText_setScale(textNoEnd, (sfVector2f) { 0.15, 0.15 });

	// récupère le sprite du portail
	texPortal = sfTexture_createFromFile(TEXTURE_PATH"/tileset/Gate_End.png", NULL);
	spPortal = sfSprite_create(texPortal);
	sfSprite_setPosition(spPortal, posGate); // position de base du portail au lancement 


	hb_portal = (sfFloatRect){posGate.x +6.5,posGate.y + 45.0f ,55.0f,15.0f };
	hb_portalRect = sfRectangleShape_create(); // hitbox du portail
	sfRectangleShape_setOutlineColor(hb_portalRect, sfRed);
	sfRectangleShape_setOutlineThickness(hb_portalRect, 0.5f);
	sfRectangleShape_setFillColor(hb_portalRect, sfTransparent);


	// récupère le sprite rituel
	rituelTextureDark = sfTexture_createFromFile(TEXTURE_PATH"/tileset/rituel_darkShadow.png", NULL);
	rituelTextureLight = sfTexture_createFromFile(TEXTURE_PATH"/tileset/rituel_lightShadow.png", NULL);

	for (int i = 0; i < 4; i++) // emplacement de base des 4 rituels
	{
		if (i == 0)
		{
			rituel[i].sprite = sfSprite_create(rituelTextureDark);
			sfSprite_setPosition(rituel[i].sprite, (sfVector2f) { 160, 750 });
			rituel[i].isPickedUp = false;
		}
		else if (i == 1)
		{
			rituel[i].sprite = sfSprite_create(rituelTextureDark);
			sfSprite_setPosition(rituel[i].sprite, (sfVector2f) { 2230, 1030 });
			rituel[i].isPickedUp = false;
		}
		else if (i == 2)
		{
			rituel[i].sprite = sfSprite_create(rituelTextureDark);
			sfSprite_setPosition(rituel[i].sprite, (sfVector2f) { 2300, 20 });
			rituel[i].isPickedUp = false;
		}
		else if (i == 3)
		{
			rituel[i].sprite = sfSprite_create(rituelTextureDark);
			sfSprite_setPosition(rituel[i].sprite, (sfVector2f) { 610, 655 });
			rituel[i].isPickedUp = false;
		}
	}

	// récupère le tileSheet de la map
	tileTexture = sfTexture_createFromFile(TEXTURE_PATH"/tileset/Document.png", NULL);
	tileSprite = sfSprite_create(tileTexture);



	// initialise les couches 1 et 2 de la tilemap a -1 pour pouvoir afficher la couche 0 sans avoir une map toute noir.
	for (int l = 1; l < NB_LAYERS; l++)
		for (int y = 0; y < MAP_HEIGHT; y++)
			for (int x = 0; x < MAP_WIDTH; x++)
				map[l][y][x] = -1; // permet d'afficher une case invisible plutot qu'une case noire si c'était égale à 0.
	
	// ouverture en mode lecture du fichier contenant la carte 
	fichier = fopen("../Data/Map/map.txt", "rt");
	if (fichier)
	{
		int tile_initMap = 0;

		for (int l = 0; l < NB_LAYERS; l++)
		{
			for (int y = 0; y < MAP_WIDTH; y++)
			{
				for (int x = 0; x < MAP_HEIGHT; x++)
				{
					if (fscanf(fichier, "%d", &tile_initMap) == 1)
						map[l][x][y] = tile_initMap;
					fgetc(fichier);
				}
				tile_initMap = fgetc(fichier);
			}
		}
	}
	else
	{
		fichier = fopen("../Data/MAP/map.txt", "w+"); // créer le fichier si il n'existe pas 
	}
	fclose(fichier);
}

// initialise la map en fichier .bin
void initMapBin()
{
	// récupère le tileSheet de la map
	tileTexture = sfTexture_createFromFile(TEXTURE_PATH"tileset1.png", NULL);
	tileSprite = sfSprite_create(tileTexture);


	for (int l = 1; l < NB_LAYERS; l++)
		for (int y = 0; y < MAP_HEIGHT; y++)
			for (int x = 0; x < MAP_WIDTH; x++)
				map[l][y][x] = -1;

	// ouverture en mode lecture du fichier contenant la carte 
	fichier = fopen("../Data/MAP/map_bin.bin", "rb");
	if (fichier)
	{
		fread(map, sizeof(int), NB_LAYERS * MAP_HEIGHT * MAP_WIDTH, fichier);
	}
	else
	{
		fichier = fopen("../Data/MAP/map_bin.bin", "w+");
	}
	fclose(fichier);
}



void updateMap(sfRenderWindow* _window)
{

	keyTimer += getDeltaTime();

	hb_portal = (sfFloatRect){ posGate.x + 6.5,posGate.y + 45.0f ,55.0f,15.0f };
	sfSprite_setPosition(spPortal, posGate);
	sfRectangleShape_setPosition(hb_portalRect, hb_portal.position);
	sfRectangleShape_setSize(hb_portalRect, hb_portal.size);



	if (state == GAME)
	{

		// passe en mode EDITOR
		if (sfKeyboard_isScancodePressed(sfScanE) && keyTimer >= 0.2f)
		{
			state = EDITOR;
			keyTimer = 0.0f;
		}


		/////////////////////////////////////////////////////
		////             TOUCHE D'INTERACTION            ////
		/////////////////////////////////////////////////////
		
		if (sfKeyboard_isScancodePressed(sfScanF) && keyTimer >= 0.2f)
		{
			sfSoundBuffer* rituelBuffer = sfSoundBuffer_createFromFile(SOUND_PATH"SFX/rituel_1-3.mp3"); // initialise le son des rituels
			sfSound* rituel_sfx = sfSound_create(rituelBuffer);

			sfSoundBuffer* last_rituelBuffer = sfSoundBuffer_createFromFile(SOUND_PATH"SFX/last_rituel.mp3"); // initialise le son du dernier rituel
			sfSound* last_rituel_sfx = sfSound_create(last_rituelBuffer);

			// interaction rituel
			for (int i = 0; i < 4; i++)
			{
				if (abs(sfSprite_getPosition(rituel[i].sprite).x+32 - position.x) <= 20 && abs(sfSprite_getPosition(rituel[i].sprite).y+32 - position.y) <= 20 && !rituel[i].isPickedUp)
				{
					if(sfxSound)
						sfSound_play(rituel_sfx);
					increment = true;
					rituel[i].isPickedUp = true;
					sfSprite_setTexture(rituel[i].sprite, rituelTextureLight, NULL);
				}
			}
			for (int y = 0; y < 4; y++)
			{
				if (increment && !keys[y].hasItem)
				{
					keys[y].hasItem = true;
					increment = false;
				}
			}

			if (abs(sfSprite_getPosition(spPortal).x - position.x) <= 30 && abs(sfSprite_getPosition(spPortal).y+25 - position.y) <= 10 && !showNoEndText)
			{
				if (keys[3].hasItem)
				{
					if (sfxSound)
						sfSound_play(last_rituel_sfx);
					state = END; // affiche l'écran de fin du jeu
				}
				else
				{
					showNoEndText = true; // affiche le message du portail
					sfText_setPosition(textNoEnd, (sfVector2f) { position.x-30.0f, position.y+10.0f });
				}
			}
			keyTimer = 0.0f;
		}

		// dessine le message du portail dans la fenêtre de jeu
		if (showNoEndText)
		{
			timerText += getDeltaTime();
			sfText_setPosition(textNoEnd, (sfVector2f) { sfText_getPosition(textNoEnd).x, sfText_getPosition(textNoEnd).y-0.01});
			if (timerText >= 1)
			{
				showNoEndText = false;
				timerText = 0.0f;
			}
		}
	}


	/////////////////////////////////////////////////////
	////                                             ////
	////        GESTION DES COMMANDES EDITOR         ////
	////                                             ////
	/////////////////////////////////////////////////////

	else if (state == EDITOR)
	{
		// passe en mode GAME depuis la fenêtre de jeu
		if (sfKeyboard_isScancodePressed(sfScanE) && keyTimer >= 0.2f)
		{
			state = GAME;
			keyTimer = 0.0f;
		}

		
		// permet de placer les rituel sur la map
		if (sfKeyboard_isScancodePressed(sfScanR) && keyTimer >= 0.2f)
		{
			if (compteur < 4)
			{
				sfVector2i mousePos = sfMouse_getPositionRenderWindow(_window);
				sfSprite_setPosition(rituel[compteur].sprite, (sfVector2f) { mousePos.x*2 - 65, mousePos.y*2 - 65 });
				compteur++;
			}
			else // si 4 rituels poser, repose les rituels à partir du premier
			{
				compteur = 0;
				sfVector2i mousePos = sfMouse_getPositionRenderWindow(_window);
				sfSprite_setPosition(rituel[compteur].sprite, (sfVector2f) { mousePos.x * 2 - 65, mousePos.y * 2 - 65 });
				compteur++;
			}
			keyTimer = 0.0f;
		}

		// pose le portail de fin
		if (sfKeyboard_isScancodePressed(sfScanT) && keyTimer >= 0.2f)
		{
			sfVector2i mousePos = sfMouse_getPositionRenderWindow(_window);
			posGate = (sfVector2f){ mousePos.x * 2 - 65, mousePos.y * 2 - 65 };
			
			keyTimer = 0.0f;
		}
		

		// pose le spawn du joueur
		if (sfKeyboard_isScancodePressed(sfScanY) && keyTimer >= 0.2f)
		{
			sfVector2i mousePos = sfMouse_getPositionRenderWindow(_window);
			position= (sfVector2f){ mousePos.x * 2 - 65, mousePos.y * 2 - 65 };

			keyTimer = 0.0f;
		}


		if (sfKeyboard_isScancodePressed(sfScanU) && keyTimer >= 0.2f)
		{
			sfVector2i mousePos = sfMouse_getPositionRenderWindow(_window);
			positionPNJ = (sfVector2f){ mousePos.x * 2 - 65, mousePos.y * 2 - 65 };

			keyTimer = 0.0f;
		}



	/////////////////////////////////////////////////////
	////             TILESHEET COMMANDS              ////
	/////////////////////////////////////////////////////

		// gestion des différentes couches de la map
		if (sfKeyboard_isKeyPressed(sfKeyF1)) 
			currentLayer = 0;

		if (sfKeyboard_isKeyPressed(sfKeyF2))
			currentLayer = 1;

		if (sfKeyboard_isKeyPressed(sfKeyF3))
			currentLayer = 2;

		// choix des tiles en fonction du spritesheet de la map sur la ligne sélectionner
		if (sfKeyboard_isKeyPressed(sfKeyNum1) && !sfKeyboard_isKeyPressed(sfKeyLControl))
			tileTypeX = 0;
		if (sfKeyboard_isKeyPressed(sfKeyNum2) && !sfKeyboard_isKeyPressed(sfKeyLControl))
			tileTypeX = 1;
		if (sfKeyboard_isKeyPressed(sfKeyNum3) && !sfKeyboard_isKeyPressed(sfKeyLControl))
			tileTypeX = 2;
		if (sfKeyboard_isKeyPressed(sfKeyNum4) && !sfKeyboard_isKeyPressed(sfKeyLControl))
			tileTypeX = 3;
		if (sfKeyboard_isKeyPressed(sfKeyNum5) && !sfKeyboard_isKeyPressed(sfKeyLControl))
			tileTypeX = 4;
		if (sfKeyboard_isKeyPressed(sfKeyNum6) && !sfKeyboard_isKeyPressed(sfKeyLControl))
			tileTypeX = 5;
		if (sfKeyboard_isKeyPressed(sfKeyNum7) && !sfKeyboard_isKeyPressed(sfKeyLControl))
			tileTypeX = 6;
		if (sfKeyboard_isKeyPressed(sfKeyNum8) && !sfKeyboard_isKeyPressed(sfKeyLControl))
			tileTypeX = 7;


		// permet de changer la ligne sélectionner du spritesheet de la map 
		if (sfKeyboard_isKeyPressed(sfKeyLControl) && sfKeyboard_isKeyPressed(sfKeyNum1))
			tileTypeY = 0;
		if (sfKeyboard_isKeyPressed(sfKeyLControl) && sfKeyboard_isKeyPressed(sfKeyNum2))
			tileTypeY = 1;
		if (sfKeyboard_isKeyPressed(sfKeyLControl) && sfKeyboard_isKeyPressed(sfKeyNum3))
			tileTypeY = 2;
		if (sfKeyboard_isKeyPressed(sfKeyLControl) && sfKeyboard_isKeyPressed(sfKeyNum4))
			tileTypeY = 3;
		if (sfKeyboard_isKeyPressed(sfKeyLControl) && sfKeyboard_isKeyPressed(sfKeyNum5))
			tileTypeY = 4;

		


		/////////////////////////////////////////////////////
		////             DEPLACEMENT EDITOR              ////
		/////////////////////////////////////////////////////

		// zoom dans le mode EDITOR
		if (sfKeyboard_isScancodePressed(sfScanNumpadPlus))
		{
			sfView_zoom(editorView, 0.999f);
			posEditorView = sfView_getCenter(editorView);
		}

		if (sfKeyboard_isScancodePressed(sfScanNumpadMinus))
		{
			sfView_zoom(editorView, 1.001f);
			posEditorView = sfView_getCenter(editorView);
		}



		// déplacement de la view dans le mode EDITOR
		if (sfKeyboard_isScancodePressed(sfScanUp) && posEditorView.y + sfView_getSize(editorView).y/2 > HEIGHT_WINDOW_GAME / 2)
		{
			posEditorView.y -= 0.4f;
			sfView_setCenter(editorView, posEditorView);
			printf("posEditorView.y = %f\n", posEditorView.y);
		}

		if (sfKeyboard_isScancodePressed(sfScanDown) && posEditorView.y - sfView_getSize(editorView).y / 2 < (HEIGHT_WINDOW_GAME/2))
		{
			posEditorView.y += 0.4f;
			sfView_setCenter(editorView, posEditorView);
			printf("posEditorView.y = %f\n", posEditorView.y);
		}

		if (sfKeyboard_isScancodePressed(sfScanRight) && posEditorView.x - sfView_getSize(editorView).x / 2 < (WIDTH_WINDOW_GAME/2))
		{
			posEditorView.x += 0.4f;
			sfView_setCenter(editorView, posEditorView);
			printf("posEditorView.x = %f\n", posEditorView.x);
		}

		if (sfKeyboard_isScancodePressed(sfScanLeft) && posEditorView.x + sfView_getSize(editorView).x / 2 > WIDTH_WINDOW_GAME/2)
		{
			posEditorView.x -= 0.4f;
			sfView_setCenter(editorView, posEditorView);
			printf("posEditorView.x = %f\n", posEditorView.x);
		}

		/////////////////////////////////////////////////////
		////               MOUSE CONTROLS                ////
		/////////////////////////////////////////////////////

		if (sfMouse_isButtonPressed(sfMouseRight))
		{
			sfVector2i mousePos = sfMouse_getPositionRenderWindow(_window);

			int x = (mousePos.x) * 2 / TILE_SIZE; // *2 pour adapter la position de la souris a la taille de la map
			int y = (mousePos.y) * 2 / TILE_SIZE; // /TILE_SIZE pour récupérer le numéro de la tile 
			if (currentLayer == 0) 
				map[currentLayer][y][x] = 32; // case noir 
			else
				map[currentLayer][y][x] = -1; // case transparente
		}

		if (sfMouse_isButtonPressed(sfMouseLeft))
		{ 
			sfVector2i mousePos = sfMouse_getPositionRenderWindow(_window);
			sfVector2f pos = { (float)mousePos.x * 2 - (tileRect.size.x / 2), (float)mousePos.y * 2 - (tileRect.size.y / 2) };

			//permet de poser la tile sélectionner
			int x = (mousePos.x * 2) / TILE_SIZE;
			int y = (mousePos.y * 2) / TILE_SIZE;

			map[currentLayer][y][x] = tileTypeX + (8 * tileTypeY); // 8 * tileTypeY permet de récupérer la tile correspondantes a la ligne du tableau sélectionner 
		}

		if (sfMouse_isButtonPressed(sfMouseMiddle))
		{
			// récupère la tile de la map pour en poser une copie ailleurss
			sfVector2i mousePos = sfMouse_getPositionRenderWindow(_window);
			int x = (mousePos.x) * 2 / TILE_SIZE;
			int y = (mousePos.y) * 2 / TILE_SIZE;


			if (map[currentLayer][y][x] >= 0)
			{
				tileTypeX = (map[currentLayer][y][x] % 8); // map[y][x] récupère le numéro de la tile aux coordonnées {y,x}, le divise par 8 et récupère le reste de cette division ( donne la colonne )
				tileTypeY = (map[currentLayer][y][x] / 8); // récupère la valeur de la tile, la divise par 8 arrondi à l'inférieur ( donne la ligne )
			}
		}
	}
}

// affichage des tiles dans la map en fonction de leur emplacement dans la tilesheet
void displayMap(sfRenderWindow* _window)
{
	for (int l = 0; l < NB_LAYERS; l++)
	{
		for (int y = 0; y < MAP_HEIGHT; y++)
		{
			for (int x = 0; x < MAP_WIDTH; x++)
			{
				if (map[l][y][x] < 0) continue; // continue == break d'un switch mais pour le if, passse à l'itération suivante (prochaine boucle du for)
			if(map[l][y][x] < 8)
			{
				tileRect.position.x = map[l][y][x] * tileRect.size.x;
				tileRect.position.y = 0;
			}
			if (map[l][y][x] >= 8 && map[l][y][x] < 16)
			{
				tileRect.position.x = (map[l][y][x] - 8) * tileRect.size.x;
				tileRect.position.y = tileRect.size.y;
			}
			if (map[l][y][x] >= 16 && map[l][y][x] < 24)
			{
				tileRect.position.x = (map[l][y][x] - 16) * tileRect.size.x;
				tileRect.position.y = tileRect.size.y*2;
			}
			if (map[l][y][x] >= 24 && map[l][y][x] < 32)
			{
				tileRect.position.x = (map[l][y][x] - 24) * tileRect.size.x;
				tileRect.position.y = tileRect.size.y*3;
			}
			if (map[l][y][x] >= 32 && map[l][y][x] < 40)
			{
				tileRect.position.x = (map[l][y][x] - 32) * tileRect.size.x;
				tileRect.position.y = tileRect.size.y*4;
			}

			sfSprite_setTextureRect(tileSprite, tileRect);
			sfVector2f pos = { x * tileRect.size.x, y * tileRect.size.y };
			sfSprite_setPosition(tileSprite, pos);
			sfRenderWindow_drawSprite(_window, tileSprite, NULL);
			}
		}
	}

	sfRenderWindow_drawSprite(_window, spPortal, NULL);

	for(int i = 0; i<4; i++)
		sfRenderWindow_drawSprite(_window, rituel[i].sprite, NULL);

	if (showNoEndText)
	{
		sfRenderWindow_drawText(_window, textNoEnd, NULL);
	}


	/////////////////////////////////////////////////////
	////                                             ////
	////   GESTION DU SPRITE SELECTIONNER AFFICHER   ////
	////                                             ////
	/////////////////////////////////////////////////////

	if (state == EDITOR)
	{
		if(tileSprite == 6)
		{
			// récupère la bonne tile a afficher selon celle qu'on à sélectionner
			tileRect.position.x = tileTypeX * tileRect.size.x;
			tileRect.position.y = tileTypeY * tileRect.size.y;

			// récupère la position de la souris pour positionner la tile
			sfVector2i iMousePos = sfMouse_getPositionRenderWindow(_window);
			iMousePos.x *= 2;
			iMousePos.y *= 2;
			sfVector2f fMousePos = { (float)iMousePos.x - (tileRect.size.x / 2) ,(float)iMousePos.y - (tileRect.size.x / 2) };
			sfSprite_setPosition(tileSprite, fMousePos);
			sfRenderWindow_setMouseCursorVisible(_window, false); // fait disparaitre le curseur pour mieux voir la tile
		}
		else
		{
			// récupère la bonne tile a afficher selon celle qu'on à sélectionner
			tileRect.position.x = tileTypeX * tileRect.size.x;
			tileRect.position.y = tileTypeY * tileRect.size.y;
			sfSprite_setTextureRect(tileSprite, tileRect);

			// récupère la position de la souris pour positionner la tile
			sfVector2i iMousePos = sfMouse_getPositionRenderWindow(_window);
			iMousePos.x *= 2;
			iMousePos.y *= 2;
			sfVector2f fMousePos = { (float)iMousePos.x - (tileRect.size.x / 2) ,(float)iMousePos.y - (tileRect.size.x / 2) };
			sfSprite_setPosition(tileSprite, fMousePos);
			sfRenderWindow_drawSprite(_window, tileSprite, NULL); // affiche la tile choisi au niveau du curseur
			sfRenderWindow_setMouseCursorVisible(_window, false); // fait disparaitre le curseur pour mieux voir la tile
		}

	}
}


/////////////////////////////////////////////////////
////                                             ////
////      GESTION DES COLLISIONS DE LA MAP       ////
////                                             ////
/////////////////////////////////////////////////////

bool collisionMapPlayer(sfFloatRect _sprite, Direction _direction, sfVector2f _vitesse)
{
	sfVector2i nextPosInTab = { 0,0 };
	sfVector2i nextPosInTab2 = { 0,0 };

	if (_direction == HAUT)
	{
		// Calcul la position dans le tableau au prochain mouvement vers le Haut ( dans les 2 cases du tableau possible si le sprite est entre 2 cases )
		nextPosInTab.x = _sprite.position.x / 32;
		nextPosInTab.y = (_sprite.position.y - _vitesse.y * getDeltaTime()) / 32;
		nextPosInTab2.x = (_sprite.position.x + _sprite.size.x) / 32;
		nextPosInTab2.y = (_sprite.position.y - _vitesse.y * getDeltaTime()) / 32;
	}
	else if (_direction == BAS)
	{
		nextPosInTab.x = _sprite.position.x / 32;
		nextPosInTab.y = (_sprite.position.y + _sprite.size.y + _vitesse.y * getDeltaTime()) / 32;
		nextPosInTab2.x = (_sprite.position.x + _sprite.size.x) / 32;
		nextPosInTab2.y = (_sprite.position.y + _sprite.size.y + _vitesse.y * getDeltaTime()) / 32;
	}
	else if (_direction == GAUCHE)
	{
		nextPosInTab.x = (_sprite.position.x - _vitesse.x * getDeltaTime()) / 32;
		nextPosInTab.y = (_sprite.position.y) / 32;
		nextPosInTab2.x = (_sprite.position.x - _vitesse.x * getDeltaTime()) / 32;
		nextPosInTab2.y = (_sprite.position.y + _sprite.size.y) / 32;
	}
	else if (_direction == DROITE)
	{
		nextPosInTab.x = (_sprite.position.x + _sprite.size.x + _vitesse.x * getDeltaTime()) / 32;
		nextPosInTab.y = _sprite.position.y / 32;
		nextPosInTab2.x = (_sprite.position.x + _sprite.size.x + _vitesse.x * getDeltaTime()) / 32;
		nextPosInTab2.y = (_sprite.position.y + _sprite.size.y) / 32;
	}
	// Si la ou les case(s) est une case non traversable ( entre 3 et 39 )
	for (int l = 0; l < NB_LAYERS; l++)
	{
		if (map[l][nextPosInTab.y][nextPosInTab.x] >= 3 && map[l][nextPosInTab.y][nextPosInTab.x] <= 7 && !player_Gmode || map[l][nextPosInTab2.y][nextPosInTab2.x] >= 3 && map[l][nextPosInTab2.y][nextPosInTab2.x] <= 7 && !player_Gmode
			|| map[l][nextPosInTab.y][nextPosInTab.x] >= 11 && map[l][nextPosInTab.y][nextPosInTab.x] <= 15 && !player_Gmode || map[l][nextPosInTab2.y][nextPosInTab2.x] >= 11 && map[l][nextPosInTab2.y][nextPosInTab2.x] <= 15 && !player_Gmode
			|| map[l][nextPosInTab.y][nextPosInTab.x] >= 19 && map[l][nextPosInTab.y][nextPosInTab.x] <= 23 && !player_Gmode || map[l][nextPosInTab2.y][nextPosInTab2.x] >= 19 && map[l][nextPosInTab2.y][nextPosInTab2.x] <= 23 && !player_Gmode
			|| map[l][nextPosInTab.y][nextPosInTab.x] >= 30 && map[l][nextPosInTab.y][nextPosInTab.x] <= 32 && !player_Gmode || map[l][nextPosInTab2.y][nextPosInTab2.x] >= 30 && map[l][nextPosInTab2.y][nextPosInTab2.x] <= 32 && !player_Gmode
			|| map[l][nextPosInTab.y][nextPosInTab.x] >= 38 && map[l][nextPosInTab.y][nextPosInTab.x] <= 39 && !player_Gmode || map[l][nextPosInTab2.y][nextPosInTab2.x] >= 38 && map[l][nextPosInTab2.y][nextPosInTab2.x] <= 39 && !player_Gmode)
		{
			return true; // retourne sfTrue si collision
		}
	}
	return false; // retourne sfFalse si pas de collision
}



/////////////////////////////////////////////////////
////                                             ////
////    SAUVEGARDE DE LA MAP EN .TXT ET .BIN     ////
////                                             ////
/////////////////////////////////////////////////////

void saveMap()
{
	fichier = fopen("../Data/MAP/map.txt", "wt");

	for (int l = 0; l < NB_LAYERS; l++)
	{
		for (int y = 0; y < MAP_WIDTH; y++)
		{
			for (int x = 0; x < MAP_HEIGHT; x++)
				fprintf(fichier, "%d ", map[l][x][y]);
			fprintf(fichier, "\n");
		}
		fprintf(fichier, "\n"); // ligne vide entre deux couches
	}
	fclose(fichier);
	return true;
}

void saveMapBin()
{
	fichier = fopen("../Data/MAP/map_bin.bin", "wb");

	fwrite(map, sizeof(int), NB_LAYERS * MAP_HEIGHT * MAP_WIDTH, fichier);

	fclose(fichier);
	return true;
}

void destroyMap()
{

}