/*
 * input.h — maps DualShock 4 (and keyboard, for dev) to high-level actions.
 * PS4/SDL layer. Not unit-tested on host (requires SDL at build time).
 */
#ifndef RAOUFI_INPUT_H
#define RAOUFI_INPUT_H

typedef enum {
  ACT_NONE = 0,
  ACT_UP, ACT_DOWN, ACT_LEFT, ACT_RIGHT,
  ACT_SELECT,   /* Cross  */
  ACT_BACK,     /* Circle */
  ACT_TAB_PREV, /* L1     */
  ACT_TAB_NEXT, /* R1     */
  ACT_INFO,     /* Triangle */
  ACT_QUIT
} Action;

/* Opens the first available game controller. Safe to call once at startup. */
void input_open(void);
void input_close(void);

/* Translate one SDL event (passed as void* to keep SDL out of this header)
 * into an Action. Returns ACT_NONE for events we ignore. */
Action input_map_event(const void *sdl_event);

#endif
