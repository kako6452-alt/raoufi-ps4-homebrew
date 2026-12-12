/*
 * render.h — SDL2 presentation layer for RAOUFI PS4.
 * Draws the current AppState. PS4/SDL layer (not host-tested).
 */
#ifndef RAOUFI_RENDER_H
#define RAOUFI_RENDER_H

#include "core/app_state.h"

/* Returns 0 on success, non-zero on failure (SDL/TTF/window/font). */
int  render_init(void);
void render_shutdown(void);

/* Draw one frame for the given state and present it. */
void render_frame(const AppState *s);

/* Logical screen size the UI is laid out against. */
#define SCREEN_W 1920
#define SCREEN_H 1080

#endif
