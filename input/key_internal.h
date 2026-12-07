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
    readonly KeyHandler **items;
    i32 count;
    i32 cap;
} WinRow;

#define KEY_LIVE_MAX_SUBS 8u
#define KEY_EVENT_MAX_SUBS 8u

/**
 * Single discrete KeyEvent subscriber binding one callback and userdata pointer.
 *
 * KeyEventFn cb - callback fired on press/double-click/triple-click/hold/release
 * any userdata  - borrowed caller context
 */
typedef struct KeyEventSub {
    KeyEventFn cb;
    any userdata;
} KeyEventSub;

/**
 * Per-key discrete event subscriber slot and active-press tracking.
 *
 * KeyEventSub subs[] - registered discrete callbacks for this key
 * u32 subCount       - active subscriber count (0..KEY_EVENT_MAX_SUBS)
 * u32 windowId       - window ID of the active press
 * u32 modifiers      - modifier mask of the active press
 * u32 clickCount     - click count of the active press
 * u64 pressTimeNs    - press timestamp while down (0 when up)
 * bool down          - true while physically pressed
 * bool holdFired     - true once KEY_EVENT_HOLD fired for this press
 * u8 _pad[6]         - alignment padding
 */
typedef struct KeyEventSlot {
    KeyEventSub subs[KEY_EVENT_MAX_SUBS];
    u32 subCount;
    u32 windowId;
    u32 modifiers;
    u32 clickCount;
    u64 pressTimeNs;
    bool down;
    bool holdFired;
    u8 _pad[6];
} KeyEventSlot;

/**
 * Single live-key subscriber binding one callback and userdata pointer.
 *
 * KeyLiveEventFn cb - callback fired on physical press/release
 * any userdata      - borrowed caller context
 */
typedef struct KeyLiveSub {
    KeyLiveEventFn cb;
    any userdata;
} KeyLiveSub;

/**
 * Per-key live state and fixed-capacity subscriber array for O(1) dispatch.
 *
 * KeyLiveState state              - current live press/release/hold metrics
 * KeyLiveSub subs[]               - registered live callbacks for this key
 * u32 subCount                    - active subscriber count (0..KEY_LIVE_MAX_SUBS)
 * u64 lastRawHidTimeNs            - most recent raw HID event timestamp for dedup
 */
typedef struct KeyLiveSlot {
    KeyLiveState state;
    KeyLiveSub subs[KEY_LIVE_MAX_SUBS];
    u32 subCount;
    u64 lastRawHidTimeNs;
} KeyLiveSlot;

#endif
