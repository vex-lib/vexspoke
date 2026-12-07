#ifndef INPUT_MOUSE_INTERNAL_H
#define INPUT_MOUSE_INTERNAL_H

#include "vex.h"
#include "input/mouse.h"

/** One queued mouse event pairing the 64-bit packed payload with its target window ID. */
typedef struct {
    u64 packed;
    u32 windowId;
    u32 pad;
} InputEvent;

/** Per-button timing, click-sequence, modifier, and long-press tracking slot. */
typedef struct {
    u64 pressTime;
    u64 lastReleaseTime;
    u64 pendingUntil;
    u64 lastHoldDuration;
    i32 taps;
    u8 lastTapMods;
    u8 longPressFired;
    u8 pad[2];
} ButtonSlot;

/** Per-window dynamic listener array for mouse handlers. */
typedef struct WinRow {
    u32 windowId;
    readonly MouseHandler **items;
    i32 count;
    i32 cap;
} WinRow;

#endif
