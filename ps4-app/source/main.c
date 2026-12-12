/* main.c — RAOUFI PS4 HOMEBREW application entry point (SDL2). PS4 layer.
 *
 * Information & discovery app for an already homebrew-enabled PS4. It does not
 * jailbreak, exploit, bypass security, or execute payloads. */
#include "render.h"
#include "input.h"
#include "core/app_state.h"
#include "core/catalog.h"
#include <SDL2/SDL.h>

/* Apply a Cross/select press according to the active tab + focus. */
static void on_select(AppState *s) {
  switch (s->tab) {
    case TAB_HOME:
      /* Home cards jump to GoldHEN / Firmware / Library / Payloads. */
      switch (s->focus) {
        case 0: app_state_set_tab(s, TAB_GOLDHEN); break;
        case 1: app_state_set_tab(s, TAB_FIRMWARE); break;
        case 2: app_state_set_tab(s, TAB_LIBRARY); break;
        case 3: app_state_set_tab(s, TAB_PAYLOADS); break;
        default: break;
      }
      break;
    case TAB_FIRMWARE:
      s->firmware_sel = s->focus; /* select the focused firmware for System view */
      break;
    case TAB_SETTINGS:
      switch (s->focus) {
        case 0: app_state_cycle_lang(s, +1); break;
        case 1: app_state_cycle_accent(s, +1); break;
        case 2: app_state_toggle_motion(s); break;
        case 3: { Lang keep = s->lang; app_state_init(s); s->lang = keep; } break;
        default: break;
      }
      break;
    default:
      /* Library/Payloads/GoldHEN/Tools: selection could open a detail overlay
       * showing the project URL. Kept minimal here. */
      break;
  }
}

int main(int argc, char **argv) {
  (void)argc; (void)argv;

  if (render_init() != 0) {
    return 1;
  }
  input_open();

  AppState state;
  app_state_init(&state);

  int running = 1;
  while (running) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      Action a = input_map_event(&e);
      switch (a) {
        case ACT_QUIT:     running = 0; break;
        case ACT_TAB_PREV: app_state_tab(&state, -1); break;
        case ACT_TAB_NEXT: app_state_tab(&state, +1); break;
        case ACT_UP:       app_state_move(&state, NAV_UP); break;
        case ACT_DOWN:     app_state_move(&state, NAV_DOWN); break;
        case ACT_LEFT:     app_state_move(&state, NAV_LEFT); break;
        case ACT_RIGHT:    app_state_move(&state, NAV_RIGHT); break;
        case ACT_SELECT:   on_select(&state); break;
        case ACT_BACK:
          if (state.tab != TAB_HOME) app_state_set_tab(&state, TAB_HOME);
          break;
        case ACT_INFO:     /* reserved: show detail overlay */ break;
        default: break;
      }
    }

    render_frame(&state);
    SDL_Delay(16); /* ~60 FPS cap alongside vsync */
  }

  input_close();
  render_shutdown();
  return 0;
}
