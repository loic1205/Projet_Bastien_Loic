#include "pnj.h"
#include <string.h>

sfTexture* texPNJ;
sfSprite* spPNJ;
sfIntRect irectPNJ = { 0, 0, 64, 64};
sfRectangleShape* hbPNJRect;

sfText* text;
sfFont* font;
sfVector2f scaleText = { 0.1, 0.1 };

sfTexture* texDialogue;
sfSprite* spDialogue;
sfIntRect irectDialogue = { 0, 0, 10000, 10000 };
sfVector2f scaleDialogue = { 0.125, 0.08 };

#define TYPE_SPEED 20.0f // lettres par seconde 

float typeTimer = 0.0f;  // temps écoulé depuis le début de la réplique
int lastDialog = 0;      // réplique de la frame précédente (pour détecter un changement)


float pnjTimer = 0.0f;
int dialog = 0;

// texte dit par le PNJ (tableau pour utiliser strlen et faire un décompte de chaque lettres)
static const char* lines[5] =
{
	"",
	"Je m'appelle Upir. \nje ne te veux aucun mal.\nje suis l\x00E1 pour t'aider.",
	"Dracula m'a enferm\x00E8 ici\ncar je m'opposais \n\x00E1 son plan.",
	"Nous nous trouvons \nretenus sous son\nch\x00E2teau.",
	"Trouve les rituels \n\x00E8parpill\x00E8s dans la cave \npour sortir d'ici."
};

sfSoundBuffer* talkingBuffer; // initialise le son du pnj
sfSound* talking_sfx;

void initPNJ()
{

	// init du PNJ
	positionPNJ = (sfVector2f){ 30.0f, 30.0f };
	texPNJ = sfTexture_createFromFile(TEXTURE_PATH"tilesetPNJ/sbire_idle.png", NULL);
	spPNJ = sfSprite_create(texPNJ);
	sfSprite_setTextureRect(spPNJ, irectPNJ);
	sfSprite_setPosition(spPNJ, positionPNJ);


	hb_pnj = (sfFloatRect){ positionPNJ.x + 27, positionPNJ.y + 35.0f,10.0f,20.0f };// hitbox du PNJ
	hbPNJRect = sfRectangleShape_create(); 
	sfRectangleShape_setFillColor(hbPNJRect, sfTransparent);
	sfRectangleShape_setOutlineColor(hbPNJRect, sfRed);
	sfRectangleShape_setOutlineThickness(hbPNJRect, 0.5f);

	// init du texte
	font = sfFont_createFromFile(FONT_PATH"fontPNJ.ttf");
	text = sfText_create(font);
	sfText_setCharacterSize(text, 100);
	sfText_scale(text, scaleText);

	// init de la bulle de dialogue
	texDialogue = sfTexture_createFromFile(TEXTURE_PATH"dialogue_text.png", NULL);
	spDialogue = sfSprite_create(texDialogue);
	sfSprite_setTextureRect(spDialogue, irectDialogue);
	sfSprite_setScale(spDialogue, scaleDialogue);
	talkingBuffer = sfSoundBuffer_createFromFile(SOUND_PATH"SFX/dialog_pnj.mp3"); // initialise le son du pnj
	talking_sfx = sfSound_create(talkingBuffer);
}

void updatePNJ() 
{
	hb_pnj = (sfFloatRect){ positionPNJ.x + 27, positionPNJ.y + 35.0f,10.0f,20.0f };
	sfRectangleShape_setPosition(hbPNJRect, hb_pnj.position);
	sfRectangleShape_setSize(hbPNJRect, hb_pnj.size);



	if (state == GAME)
	{
		pnjTimer += getDeltaTime();
		// arrête le sfx du dialog selon la longueur du text
		if (dialog == 1 && pnjTimer > 3.55f)
			sfSound_pause(talking_sfx);
		if (dialog == 2 && pnjTimer > 2.8f)
			sfSound_pause(talking_sfx);
		if (dialog == 3 && pnjTimer > 2.55f)
			sfSound_pause(talking_sfx);
		if (dialog == 4 && pnjTimer > 3.25f)
			sfSound_pause(talking_sfx);
		// interactions avec le pnj pour initier le dialogue
		if (sfKeyboard_isScancodePressed(sfScanF) && pnjTimer > 0.2f && abs(position.x - positionPNJ.x) <= 20 && abs(position.y - positionPNJ.y) <= 20 && !isTalking)
		{
			pnjTimer = 0.0f;
			isTalking = true;
			sfx_isLooping = true;
			if (dialog == 0)
				dialog = 1;
			sfSound_play(talking_sfx);
			sfSound_setLooping(talking_sfx, sfx_isLooping);
		}		

		// continue le dialogue une fois qu'il a était initié et le remet à zéro pour pouvoir relancer le dialogue
		if (sfKeyboard_isScancodePressed(sfScanEnter) && pnjTimer > 0.2f && isTalking)
		{
			pnjTimer = 0.0f;

			int total = (int)strlen(lines[dialog]);
			if ((int)(typeTimer * TYPE_SPEED) < total)
			{
				typeTimer = total / TYPE_SPEED;
				if (sfx_isLooping)
					sfSound_pause(talking_sfx);
			}
			else
			{
				dialog++;
				sfSound_play(talking_sfx);
				if (dialog > 4)
				{
					dialog = 0;
					isTalking = false;
					sfSound_stop(talking_sfx);
				}
			}
		}
		sfSprite_setPosition(spPNJ, positionPNJ);
	}

	// nouvelle réplique : on repart de zéro
	if (dialog != lastDialog)
	{
		typeTimer = 0.0f;
		lastDialog = dialog;
	}
	if (isTalking)
		typeTimer += getDeltaTime();

	sfText_setPosition(text, (sfVector2f) { posView.x - 60, posView.y + 40 });
	sfSprite_setPosition(spDialogue, (sfVector2f) { posView.x - 70, posView.y + 10 });
}

void displayPNJ(sfRenderWindow* _window)
{
	/////////////////////////////////////////////////////
	////                DIALOGUE PNJ                 ////
	/////////////////////////////////////////////////////

	if (isTalking && dialog >= 1 && dialog <= 4)
	{
		static char buffer[256];

		int total = (int)strlen(lines[dialog]);
		int shown = (int)(typeTimer * TYPE_SPEED);
		if (shown > total) shown = total;

		memcpy(buffer, lines[dialog], shown); // copie n caractères de lines[dialog] dans Buffer. si la copie correspond a Buffer, renvoie le caractère pointer par Buffer.
		buffer[shown] = '\0';

		sfText_setString(text, buffer);
		sfRenderWindow_drawSprite(_window, spDialogue, NULL);
		sfRenderWindow_drawText(_window, text, NULL);
	}

	sfRenderWindow_drawSprite(_window, spPNJ, NULL);
	if (debugMode)
		sfRenderWindow_drawRectangleShape(_window, hbPNJRect, NULL);


}
