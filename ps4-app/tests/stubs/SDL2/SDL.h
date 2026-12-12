/* MINIMAL SDL2 STUB — host syntax-check ONLY. Not real SDL, not used by the
 * PS4 build. Declares just the subset of SDL used by RAOUFI PS4 so that
 * `clang -fsyntax-only` can validate our own code's internal consistency. */
#ifndef STUB_SDL_H
#define STUB_SDL_H
#include <stdint.h>
typedef uint8_t Uint8;
typedef uint32_t Uint32;

#define SDL_INIT_VIDEO 1u
#define SDL_INIT_GAMECONTROLLER 2u
#define SDL_WINDOWPOS_CENTERED 0
#define SDL_WINDOW_FULLSCREEN_DESKTOP 1u
#define SDL_WINDOW_SHOWN 4u
#define SDL_RENDERER_ACCELERATED 2u
#define SDL_RENDERER_PRESENTVSYNC 4u
#define SDL_TEXTUREACCESS_STATIC 0
#define SDL_BLENDMODE_BLEND 1
#define SDL_PIXELFORMAT_RGBA32 376840196u

typedef enum {
  SDL_QUIT = 0x100, SDL_KEYDOWN = 0x300,
  SDL_CONTROLLERBUTTONDOWN = 0x650, SDL_CONTROLLERDEVICEADDED = 0x653
} SDL_EventType;

enum {
  SDL_CONTROLLER_BUTTON_A, SDL_CONTROLLER_BUTTON_B, SDL_CONTROLLER_BUTTON_X,
  SDL_CONTROLLER_BUTTON_Y, SDL_CONTROLLER_BUTTON_LEFTSHOULDER,
  SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_CONTROLLER_BUTTON_DPAD_UP,
  SDL_CONTROLLER_BUTTON_DPAD_DOWN, SDL_CONTROLLER_BUTTON_DPAD_LEFT,
  SDL_CONTROLLER_BUTTON_DPAD_RIGHT
};
typedef int SDL_Keycode;
#define SDLK_UP 1
#define SDLK_DOWN 2
#define SDLK_LEFT 3
#define SDLK_RIGHT 4
#define SDLK_RETURN 5
#define SDLK_SPACE 6
#define SDLK_BACKSPACE 7
#define SDLK_ESCAPE 8
#define SDLK_q 9
#define SDLK_e 10
#define SDLK_i 11

typedef struct { int x, y, w, h; } SDL_Rect;
typedef struct { Uint8 r, g, b, a; } SDL_Color;
typedef struct { int w, h; } SDL_Surface;
typedef struct SDL_Window SDL_Window;
typedef struct SDL_Renderer SDL_Renderer;
typedef struct SDL_Texture SDL_Texture;
typedef struct SDL_GameController SDL_GameController;

typedef struct { SDL_Keycode sym; } SDL_Keysym;
typedef struct { Uint32 type; SDL_Keysym keysym; } SDL_KeyboardEvent;
typedef struct { Uint32 type; Uint8 button; } SDL_ControllerButtonEvent;
typedef union {
  Uint32 type;
  SDL_KeyboardEvent key;
  SDL_ControllerButtonEvent cbutton;
} SDL_Event;

int  SDL_Init(Uint32);
void SDL_Quit(void);
const char *SDL_GetError(void);
SDL_Window   *SDL_CreateWindow(const char*, int, int, int, int, Uint32);
SDL_Renderer *SDL_CreateRenderer(SDL_Window*, int, Uint32);
void SDL_RenderSetLogicalSize(SDL_Renderer*, int, int);
void SDL_DestroyRenderer(SDL_Renderer*);
void SDL_DestroyWindow(SDL_Window*);
void SDL_SetRenderDrawColor(SDL_Renderer*, Uint8, Uint8, Uint8, Uint8);
void SDL_RenderFillRect(SDL_Renderer*, const SDL_Rect*);
void SDL_RenderClear(SDL_Renderer*);
void SDL_RenderPresent(SDL_Renderer*);
void SDL_RenderCopy(SDL_Renderer*, SDL_Texture*, const SDL_Rect*, const SDL_Rect*);
SDL_Texture *SDL_CreateTextureFromSurface(SDL_Renderer*, SDL_Surface*);
SDL_Texture *SDL_CreateTexture(SDL_Renderer*, Uint32, int, int, int);
void SDL_UpdateTexture(SDL_Texture*, const SDL_Rect*, const void*, int);
void SDL_SetTextureBlendMode(SDL_Texture*, int);
void SDL_SetRenderDrawBlendMode(SDL_Renderer*, int);
void SDL_FreeSurface(SDL_Surface*);
void SDL_DestroyTexture(SDL_Texture*);
int  SDL_NumJoysticks(void);
int  SDL_IsGameController(int);
SDL_GameController *SDL_GameControllerOpen(int);
void SDL_GameControllerClose(SDL_GameController*);
int  SDL_PollEvent(SDL_Event*);
void SDL_Delay(Uint32);
#endif
