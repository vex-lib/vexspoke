#ifndef INPUT_KEY_INTERNAL_H
#define INPUT_KEY_INTERNAL_H

#include "vex.h"
#include "input/key.h"

/** One queued key event pairing the 64-bit packed payload with its target window ID. */
typedef struct {
    u64 packed;
    u32 windowId;
    u32 pad;
} InputEvent;

/** Per-key timing, tap-sequence, modifier, and long-press tracking slot. */
typedef struct {
    u64 pressTime;
    u64 lastReleaseTime;
    u64 pendingUntil;
    u64 lastHoldDuration;
    i32 taps;
    u8 lastTapMods;
    u8 longPressFired;
    u8 pad[2];
} KeySlot;

/** Per-window dynamic listener array for key handlers. */
typedef struct WinRow {
    u32 windowId;
    const KeyHandler **items;
    i32 count;
    i32 cap;
} WinRow;

#endif
