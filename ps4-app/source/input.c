/* input.c — DualShock 4 + keyboard -> Action mapping (SDL2). PS4 layer. */
#include "input.h"
#include <stddef.h>
#include <SDL2/SDL.h>

static SDL_GameController *g_pad = NULL;

void input_open(void) {
  if (g_pad) return;
  for (int i = 0; i < SDL_NumJoysticks(); i++) {
    if (SDL_IsGameController(i)) {
      g_pad = SDL_GameControllerOpen(i);
      if (g_pad) break;
    }
  }
}

void input_close(void) {
  if (g_pad) { SDL_GameControllerClose(g_pad); g_pad = NULL; }
}

Action input_map_event(const void *sdl_event) {
  const SDL_Event *e = (const SDL_Event *)sdl_event;
  if (!e) return ACT_NONE;

  switch (e->type) {
    case SDL_QUIT:
      return ACT_QUIT;

    case SDL_CONTROLLERDEVICEADDED:
      input_open();
      return ACT_NONE;

    case SDL_CONTROLLERBUTTONDOWN:
      switch (e->cbutton.button) {
        case SDL_CONTROLLER_BUTTON_DPAD_UP:        return ACT_UP;
        case SDL_CONTROLLER_BUTTON_DPAD_DOWN:      return ACT_DOWN;
        case SDL_CONTROLLER_BUTTON_DPAD_LEFT:      return ACT_LEFT;
        case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:     return ACT_RIGHT;
        /* SDL "A" is the bottom face button = Cross on DualShock 4. */
        case SDL_CONTROLLER_BUTTON_A:              return ACT_SELECT;
        /* SDL "B" is the right face button = Circle. */
        case SDL_CONTROLLER_BUTTON_B:              return ACT_BACK;
        /* SDL "Y" = top face button = Triangle. */
        case SDL_CONTROLLER_BUTTON_Y:              return ACT_INFO;
        case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:   return ACT_TAB_PREV;
        case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:  return ACT_TAB_NEXT;
        default:                                   return ACT_NONE;
      }

    case SDL_KEYDOWN: /* developer convenience on desktop builds */
      switch (e->key.keysym.sym) {
        case SDLK_UP:       return ACT_UP;
        case SDLK_DOWN:     return ACT_DOWN;
        case SDLK_LEFT:     return ACT_LEFT;
        case SDLK_RIGHT:    return ACT_RIGHT;
        case SDLK_RETURN:
        case SDLK_SPACE:    return ACT_SELECT;
        case SDLK_BACKSPACE:
        case SDLK_ESCAPE:   return ACT_BACK;
        case SDLK_q:        return ACT_TAB_PREV;
        case SDLK_e:        return ACT_TAB_NEXT;
        case SDLK_i:        return ACT_INFO;
        default:            return ACT_NONE;
      }

    default:
      return ACT_NONE;
  }
}
