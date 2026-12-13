/* main.c — RAOUFI PS4 HOMEBREW application entry point (SDL2). English only.
 *
 * Information & discovery app plus userland homebrew utilities (FTP server,
 * system info, persistent config, app launch) for an already homebrew-enabled
 * PS4. It does not jailbreak, exploit, bypass security, or execute payloads. */
#include "render.h"
#include "input.h"
#include "core/app_state.h"
#include "core/catalog.h"
#include "config.h"
#include "net/ftp.h"
#include "sysinfo.h"
#include <SDL2/SDL.h>
#include <string.h>

static Config     g_cfg;
static FtpServer *g_ftp = NULL;

/* Persist current settings + FTP state to disk. */
static void save_cfg(const AppState *s) {
  config_set_int(&g_cfg, "accent", (int)s->accent);
  config_set_bool(&g_cfg, "reduce_motion", s->reduce_motion);
  config_set_int(&g_cfg, "firmware_sel", s->firmware_sel);
  config_set_bool(&g_cfg, "ftp_enabled", s->ftp_running);
  if (g_ftp) config_set_int(&g_cfg, "ftp_port", ftp_port(g_ftp));
  config_save(&g_cfg, config_default_path());
}

static void ftp_toggle(AppState *s) {
  if (!g_ftp) return;
  if (s->ftp_running) {
    ftp_stop(g_ftp);
    s->ftp_running = 0;
  } else if (ftp_start(g_ftp) == 0) {
    s->ftp_running = 1;
    s->ftp_port = ftp_port(g_ftp);
  }
  save_cfg(s);
}

/* Apply a Cross/select press according to the active tab + focus. */
static void on_select(AppState *s) {
  switch (s->tab) {
    case TAB_HOME:
      switch (s->focus) {
        case 0: app_state_set_tab(s, TAB_GOLDHEN); break;
        case 1: app_state_set_tab(s, TAB_FIRMWARE); break;
        case 2: app_state_set_tab(s, TAB_LIBRARY); break;
        case 3: app_state_set_tab(s, TAB_PAYLOADS); break;
        default: break;
      }
      break;
    case TAB_FIRMWARE:
      s->firmware_sel = s->focus;
      save_cfg(s);
      break;
    case TAB_TOOLS:
      if (s->focus == 0) ftp_toggle(s);
      break;
    case TAB_SETTINGS:
      switch (s->focus) {
        case 0: app_state_cycle_accent(s, +1); save_cfg(s); break;
        case 1: app_state_toggle_motion(s); save_cfg(s); break;
        case 2: { /* reset settings, keep FTP state */
          int run = s->ftp_running, port = s->ftp_port;
          app_state_init(s);
          s->ftp_running = run; s->ftp_port = port;
          save_cfg(s);
        } break;
        default: break;
      }
      break;
    default:
      break;
  }
}

static void apply_config(AppState *s) {
  int acc = config_get_int(&g_cfg, "accent", ACCENT_BLUE);
  if (acc >= 0 && acc < ACCENT_COUNT) s->accent = (Accent)acc;
  s->reduce_motion = config_get_bool(&g_cfg, "reduce_motion", 0);
  int fw = config_get_int(&g_cfg, "firmware_sel", s->firmware_sel);
  if (fw >= 0 && fw < catalog_fw_count()) s->firmware_sel = fw;
}

int main(int argc, char **argv) {
  (void)argc; (void)argv;

  config_init(&g_cfg);
  config_load(&g_cfg, config_default_path());   /* ok if absent -> defaults */

#if defined(RAOUFI_PS4)
  /* OpenOrbis apps must hide the boot splash for their own window to appear. */
  extern int sceSystemServiceHideSplashScreen(void);
  sceSystemServiceHideSplashScreen();
#endif

  if (render_init() != 0) return 1;
  input_open();

  AppState state;
  app_state_init(&state);
  apply_config(&state);

  /* FTP server: root + port from config; start now if enabled. */
  const char *root = config_get(&g_cfg, "ftp_root",
#if defined(RAOUFI_PS4)
                                "/data"
#else
                                "."
#endif
  );
  int port = config_get_int(&g_cfg, "ftp_port", 2121);
  g_ftp = ftp_create(root, port, NULL, NULL);
  /* Default OFF so nothing network-related runs at first launch; user starts it
   * from the Tools tab. (Once started, the choice persists in the config.) */
  if (g_ftp && config_get_bool(&g_cfg, "ftp_enabled", 0) && ftp_start(g_ftp) == 0) {
    state.ftp_running = 1;
    state.ftp_port = ftp_port(g_ftp);
  }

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
        case ACT_BACK:     if (state.tab != TAB_HOME) app_state_set_tab(&state, TAB_HOME); break;
        case ACT_INFO:     break;
        default: break;
      }
    }
    render_frame(&state);
    SDL_Delay(16);
  }

  save_cfg(&state);
  if (g_ftp) ftp_destroy(g_ftp);
  input_close();
  render_shutdown();
  return 0;
}
