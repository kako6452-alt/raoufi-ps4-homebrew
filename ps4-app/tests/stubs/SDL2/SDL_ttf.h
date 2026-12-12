/* MINIMAL SDL_ttf STUB — host syntax-check ONLY. Not real SDL_ttf. */
#ifndef STUB_SDL_TTF_H
#define STUB_SDL_TTF_H
#include "SDL2/SDL.h"
typedef struct TTF_Font TTF_Font;
int  TTF_Init(void);
void TTF_Quit(void);
const char *TTF_GetError(void);
TTF_Font *TTF_OpenFont(const char*, int);
void TTF_CloseFont(TTF_Font*);
SDL_Surface *TTF_RenderUTF8_Blended(TTF_Font*, const char*, SDL_Color);
#endif
