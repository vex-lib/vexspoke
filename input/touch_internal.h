#ifndef INPUT_TOUCH_INTERNAL_H
#define INPUT_TOUCH_INTERNAL_H

#include "vex.h"
#include "input/touch.h"

/** One queued touch event pairing the 64-bit packed payload with its target window ID. */
typedef struct {
    u64 packed;
    u32 windowId;
    u32 pad;
} InputEvent;

/** Per-touch-finger timing, tap count, and latest action slot. */
typedef struct {
    u64 pressTime;
    u64 lastHoldDuration;
    u64 lastReleaseTime;
    i32 taps;
    i32 action;
} TouchSlot;

/** Per-touch-finger coordinates and pressure snapshot. */
typedef struct {
    d64 x;
    d64 y;
    d64 pressure;
    u64 pad;
} TouchPos;

/** Per-window dynamic listener array for touch handlers. */
typedef struct WinRow {
    u32 windowId;
    readonly TouchHandler **items;
    i32 count;
    i32 cap;
} WinRow;

#endif
