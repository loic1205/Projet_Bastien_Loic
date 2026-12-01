#pragma once
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <Windows.h>
#include <CSFML/Graphics.h>
#include <CSFML/Audio.h>
#include <math.h>

#define TEXTURE_PATH "..\\Data\\textures\\"
#define ITEMS_PATH "..\\Data\\textures\\items\\"
#define MAP_PATH "..\\Data\\maps\\"
#define FONT_PATH "..\\Data\\font\\"
#define SOUND_PATH "..\\Data\\sounds\\"
#define MAP_WIDTH 80
#define MAP_HEIGHT 40
#define TILE_SIZE 32
#define WIDTH_WINDOW_GAME MAP_WIDTH * TILE_SIZE
#define HEIGHT_WINDOW_GAME MAP_HEIGHT * TILE_SIZE





bool generalSound;
bool sfxSound;
bool musicSound;
bool isTalking;
bool player_Gmode;
bool debugMode;
bool endGame;
bool reset;
bool bossWasHit;

typedef enum { BAS, HAUT, GAUCHE, DROITE }Direction;
typedef enum { MENU, GAME, EDITOR, PAUSE_MENU, SETTINGS, END, DEATH }State;
State state;
State previousState;
FILE* fichier;


typedef struct Rituel Rituel;
struct Rituel {
	sfSprite* sprite;
	bool isPickedUp;
};
Rituel rituel[4];
sfSprite* spPortal;

sfText* textNoEnd;
bool showNoEndText;

sfView* editorView;
sfVector2f posView;
sfVector2f posEditorView;

sfSprite* spPlayer;
sfVector2f position;
sfFloatRect hb_Player;
sfFloatRect hb_portal;
sfFloatRect hb_pnj;
sfFloatRect hb_boss;
sfFloatRect irectPlayerAttack;

void initTools();
void restartClock();
float getDeltaTime();
bool collisionPlayer_Sprite(sfFloatRect _fRectPlayer, sfFloatRect _fRectSprite, Direction _direction, sfVector2f _vitesse);

