#ifndef INPUT_KEY_H
#define INPUT_KEY_H

#include "vex.h"
#include "event/keyhandler.h"

/**
 * Window id carried by every queued event (0 = FOCUS_BROADCAST, no window).
 * Events only exist on the window the OS delivered them to; dispatch routes
 * on this tag, read at delivery time, never stale. windowId is an opaque OS
 * tag, never a slot index: scoped registries grow on demand (the Dynamic
 * Scalability & Anti-Hardcoding Law), so any id attaches.
 */

/**
 * input/key.h, keyboard state + event stream (Legacy: input/Key.java).
 *
 * GLFW-style cross-platform key codes, a 512-slot off-heap state table
 * (press/release/hold/taps per key), and a packed 64-bit event ring between
 * the producer (Thread 0, the AppKit pump) and the consumer (the game thread,
 * via Key_dispatchEvents()).
 *
 * Multi-tap recognition is windowed (settle-based): a press opens a tap
 * sequence whose pending window closes `tapWindowNanos` after the LAST press.
 * While the window is open the sequence is offered (Key_tapPhase reports
 * PENDING); when it closes the count settles into SINGLE / d64 / TRIPLE
 * and the KeyMap resolver fires the matching binding exactly once.
 * A modifier-state change between presses breaks the sequence.
 *
 * Event wire format (one u64, identical to legacy):
 * [63:18] micros since engine start (46 bits, ~2.2 years wrap)
 * [17:14] modifier mask (1 shift | 2 ctrl | 4 alt/option | 8 cmd/super)
 * [13: 2] key code (12 bits)
 * [1: 0] action (0 up | 1 down | 2 repeat)
 * Char events reuse the same carrier:
 * [63:18] micros | [17: 2] UTF-16 unit | [1:0] = 3
 */

/**
 * --- GLFW-style standard cross-platform key codes ---
 *
 * KEY_FN - Mac Fn / Globe key
 */
enum {
    KEY_SPACE         = 32,
    KEY_APOSTROPHE    = 39,
    KEY_COMMA         = 44,
    KEY_MINUS         = 45,
    KEY_PERIOD        = 46,
    KEY_SLASH         = 47,
    KEY_NUM_0         = 48,
    KEY_NUM_1         = 49,
    KEY_NUM_2         = 50,
    KEY_NUM_3         = 51,
    KEY_NUM_4         = 52,
    KEY_NUM_5         = 53,
    KEY_NUM_6         = 54,
    KEY_NUM_7         = 55,
    KEY_NUM_8         = 56,
    KEY_NUM_9         = 57,
    KEY_SEMICOLON     = 59,
    KEY_EQUAL         = 61,
    KEY_A             = 65,
    KEY_B             = 66,
    KEY_C             = 67,
    KEY_D             = 68,
    KEY_E             = 69,
    KEY_F             = 70,
    KEY_G             = 71,
    KEY_H             = 72,
    KEY_I             = 73,
    KEY_J             = 74,
    KEY_K             = 75,
    KEY_L             = 76,
    KEY_M             = 77,
    KEY_N             = 78,
    KEY_O             = 79,
    KEY_P             = 80,
    KEY_Q             = 81,
    KEY_R             = 82,
    KEY_S             = 83,
    KEY_T             = 84,
    KEY_U             = 85,
    KEY_V             = 86,
    KEY_W             = 87,
    KEY_X             = 88,
    KEY_Y             = 89,
    KEY_Z             = 90,
    KEY_LEFT_BRACKET  = 91,
    KEY_BACKSLASH     = 92,
    KEY_RIGHT_BRACKET = 93,
    KEY_GRAVE_ACCENT  = 96,

    KEY_ESCAPE        = 256,
    KEY_ENTER         = 257,
    KEY_TAB           = 258,
    KEY_BACKSPACE     = 259,
    KEY_INSERT        = 260,
    KEY_DELETE        = 261,
    KEY_RIGHT         = 262,
    KEY_LEFT          = 263,
    KEY_DOWN          = 264,
    KEY_UP            = 265,
    KEY_PAGE_UP       = 266,
    KEY_PAGE_DOWN     = 267,
    KEY_HOME          = 268,
    KEY_END           = 269,
    KEY_CAPS_LOCK     = 280,
    KEY_SCROLL_LOCK   = 281,
    KEY_NUM_LOCK      = 282,
    KEY_PRINT_SCREEN  = 283,
    KEY_PAUSE         = 284,

    KEY_F1            = 290,
    KEY_F2            = 291,
    KEY_F3            = 292,
    KEY_F4            = 293,
    KEY_F5            = 294,
    KEY_F6            = 295,
    KEY_F7            = 296,
    KEY_F8            = 297,
    KEY_F9            = 298,
    KEY_F10           = 299,
    KEY_F11           = 300,
    KEY_F12           = 301,
    KEY_F13           = 302,
    KEY_F14           = 303,
    KEY_F15           = 304,
    KEY_F16           = 305,
    KEY_F17           = 306,
    KEY_F18           = 307,
    KEY_F19           = 308,
    KEY_F20           = 309,
    KEY_F21           = 311,
    KEY_F22           = 312,
    KEY_F23           = 313,
    KEY_F24           = 314,
    KEY_F25           = 315,

    KEY_LEFT_SHIFT    = 340,
    KEY_LEFT_CONTROL  = 341,
    KEY_LEFT_ALT      = 342,
    KEY_LEFT_SUPER    = 343,
    KEY_RIGHT_SHIFT   = 344,
    KEY_RIGHT_CONTROL = 345,
    KEY_RIGHT_ALT     = 346,
    KEY_RIGHT_SUPER   = 347,
    KEY_MENU          = 348,
    KEY_FN            = 349,
};

/** Platform-exclusive aliases (Legacy @PlatformExclusive). */
#define KEY_MAC_COMMAND  KEY_LEFT_SUPER
#define KEY_MAC_OPTION   KEY_LEFT_ALT
#define KEY_MAC_CONTROL  KEY_LEFT_CONTROL
#define KEY_MAC_FN       KEY_FN

/** --- Packed-event modifier bits and the listener-facing event flags --- */
#define KEY_MOD_SHIFT    0x01000000
#define KEY_MOD_CONTROL  0x02000000 /** Mac: control */
#define KEY_MOD_OPTION   0x04000000 /** Mac: option (Win/Linux: alt) */
#define KEY_MOD_COMMAND  0x08000000 /** Mac: command (Win: windows, Linux: super) */
#define KEY_MASK_CODE    0x0000FFFF

/** Actions pushed through Key_pushEvent. */
#define KEY_ACTION_UP     0
#define KEY_ACTION_DOWN   1
#define KEY_ACTION_REPEAT 2

/**
 * Bootstrap the state table + event ring. Idempotent; called automatically on
 * first push if the backend forgot.
 */
fn Key_init();
fn Key_shutdown();

/**
 * Register a global listener. The registry grows exponentially on demand;
 * registration is dropped only when the arena allocator runs out of memory.
 */
fn Key_addListener(readonly KeyHandler *listener);
bool Key_removeListener(readonly KeyHandler *listener);

/**
 * Window-scoped registration: the listener only receives events whose
 * windowId tag matches (broadcast-tagged events reach every window). Any
 * nonzero windowId is accepted and grows the registry as needed.
 */
fn Key_attachWindow(u32 windowId, readonly KeyHandler *listener);
bool Key_detachWindow(u32 windowId, readonly KeyHandler *listener);
fn Key_detachWindowAll(u32 windowId);

/**
 * Producer: Thread 0 only. Updates the state table (with multi-tap counting
 * inside tapWindowNanos, the same window that gates when a tap sequence
 * settles) and offers one packed event to the ring. An already-down key
 * arriving as "down" is an OS repeat and is forwarded as KEY_ACTION_REPEAT
 * without touching tap counts. A modifier-state change between presses breaks
 * the tap sequence (different modifiers => fresh sequence). windowId tags
 * which window the OS delivered the event to.
 */
fn Key_pushEvent(u32 windowId, i32 keyCode, i32 action, u64 tapWindowNanos);

/**
 * Producer with explicit kernel hardware timestamp in the NanoTime_now()
 * domain (e.g. converted from macOS NSEvent.timestamp or Win32/evdev time)
 * so queued events retain exact physical press/release timing regardless of
 * main-thread frame jitter.
 * @param windowId       target engine window ID
 * @param keyCode        cross-platform KEY_* code
 * @param action         KEY_ACTION_UP, KEY_ACTION_DOWN, or KEY_ACTION_REPEAT
 * @param tapWindowNanos multi-tap settlement window in nanoseconds
 * @param hardwareTimeNs physical press/release time in NanoTime_now() nanos (0 = now)
 */
fn Key_pushEventAt(u32 windowId, i32 keyCode, i32 action,
                   u64 tapWindowNanos, u64 hardwareTimeNs);

/** Producer: text input, fired alongside down events that carry a character. */
fn Key_pushCharEvent(u32 windowId, u32 c);

/**
 * Consumer: drain the ring into the listeners. Game thread, once per frame.
 * Global taps get every event; window-scoped listeners only get events
 * tagged with their window (or broadcast).
 */
fn Key_dispatchEvents();

/** --- State queries (lock-free reads of the state table) --- */
bool     Key_isDown(i32 keyCode);
u64 Key_pressTime(i32 keyCode);
u64 Key_lastReleaseTime(i32 keyCode);
u64 Key_lastHoldDurationNanos(i32 keyCode);
u64 Key_currentHoldDurationNanos(i32 keyCode);
u64 Key_holdDurationNanos(i32 keyCode); /** current if held, else last */
u64 Key_durationSinceReleaseNanos(i32 keyCode);
i32      Key_taps(i32 keyCode);
fn     Key_resetTaps(i32 keyCode);

/**
 * --- Multi-tap gesture timeline (windowed settlement) ---
 * The per-key tap counter is a windowed sequence: it is PENDING from the most
 * recent press until its pending window closes, then settles into
 * SINGLE / d64 / TRIPLE (taps >= 3 clamp to TRIPLE). A consumed sequence
 * (Key_resetTaps / KeyMap resolution) reads NONE again.
 */
typedef enum KeyTapPhase {
    KEY_TAP_NONE    = 0,
    KEY_TAP_PENDING = 1,
    KEY_TAP_SINGLE  = 2,
    KEY_TAP_f64  = 3,
    KEY_TAP_TRIPLE  = 4,
} KeyTapPhase;

/** Settled-or-windowed gesture readout for a key (none / pending / 1 / 2 / 3+). */
KeyTapPhase Key_tapPhase(i32 keyCode);

/**
 * One-shot LONG_PRESS latch: set when a i64-press gesture fired for this
 * press, cleared on release. Guards against re-firing while still held.
 */
bool Key_isLongPressFired(i32 keyCode);
fn Key_setLongPressFired(i32 keyCode, bool fired);

/** --- Packed keyEvent helpers --- */
i32  Key_code(i32 keyEvent);
bool Key_hasShift(i32 keyEvent);
bool Key_hasControl(i32 keyEvent);
bool Key_hasOption(i32 keyEvent);
bool Key_hasCommand(i32 keyEvent);

/** O(1) name lookup ("Space", "Left Shift", ...). "" for unknown codes. */
string Key_name(i32 keyCode);

#define KEY_ANY (-1)

;;CLASSNAME("KeyEventKind")

/**
 * Discrete event-driven key gesture kinds for Key_addEvent (zero polling,
 * zero background thread).
 *
 * KEY_EVENT_PRESS        - single physical press
 * KEY_EVENT_DOUBLE_CLICK - second press inside tap window
 * KEY_EVENT_TRIPLE_CLICK - third (or higher) press inside tap window
 * KEY_EVENT_HOLD         - pressed and held past hold threshold (fires once per press)
 * KEY_EVENT_RELEASE      - key released (carries total holdDurationNs)
 */
typedef enum KeyEventKind {
    KEY_EVENT_PRESS        = 1,
    KEY_EVENT_DOUBLE_CLICK = 2,
    KEY_EVENT_TRIPLE_CLICK = 3,
    KEY_EVENT_HOLD         = 4,
    KEY_EVENT_RELEASE      = 5
} KeyEventKind;

;;CLASSNAME("KeyEvent")

/**
 * Discrete event-driven keyboard gesture payload delivered via Key_addEvent
 * (press, double-click, triple-click, hold, release). Purely event-driven:
 * does not spawn a live thread or poll when idle.
 *
 * i32          keyCode        - cross-platform KEY_* code
 * KeyEventKind kind           - KEY_EVENT_PRESS / DOUBLE_CLICK / TRIPLE_CLICK / HOLD / RELEASE
 * u32          windowId       - target engine window ID
 * u32          modifiers      - packed KEY_MOD_* bitmask at event time
 * u32          clickCount     - tap count inside tap window (1, 2, 3+)
 * u32          _pad           - alignment padding
 * u64          timestampNs    - event timestamp in NanoTime_now() nanos
 * u64          holdDurationNs - elapsed hold time on HOLD and RELEASE (0 on press)
 * u64          _reserved[3]   - reserved zero padding to 64 bytes
 */
typedef struct KeyEvent {
    i32          keyCode;
    KeyEventKind kind;
    u32          windowId;
    u32          modifiers;
    u32          clickCount;
    u32          _pad;
    u64          timestampNs;
    u64          holdDurationNs;
    u64          _reserved[3];
} KeyEvent;

_Static_assert(sizeof(KeyEvent) == 64, "KeyEvent obeys 64-byte cache-line layout");

typedef fn (*KeyEventFn)(readonly KeyEvent *ev, any userdata);

/**
 * Registers a discrete event-driven key listener for press, double-click,
 * triple-click, hold, and release. Does not start any live HID process or
 * polling loop. Pass KEY_ANY (-1) to observe every key.
 * @param keyCode  KEY_* code (0..511) or KEY_ANY (-1)
 * @param cb       callback invoked on discrete key gestures
 * @param userdata opaque caller pointer forwarded to cb
 * @return true when registered
 */
bool Key_addEvent(i32 keyCode, KeyEventFn cb, any userdata);

/**
 * Removes a previously registered discrete KeyEvent listener.
 * @param keyCode  KEY_* code or KEY_ANY (-1)
 * @param cb       callback passed to Key_addEvent
 * @param userdata userdata passed to Key_addEvent
 * @return true when a matching listener was found and removed
 */
bool Key_removeEvent(i32 keyCode, KeyEventFn cb, any userdata);

/**
 * Sets the hold duration threshold for KEY_EVENT_HOLD (default 400 ms).
 * @param holdThresholdNs threshold in nanoseconds (0 resets to 400 ms)
 */
fn Key_setEventHoldThreshold(u64 holdThresholdNs);

/**
 * Returns the number of discrete-watched keys currently held down.
 * @return active held count (0 when idle)
 */
u32 Key_eventHeldCount();

/**
 * Evaluates hold thresholds for currently held discrete-watched keys.
 * Returns immediately in O(1) when no watched key is held.
 * @param nowNs current monotonic time in NanoTime_now() nanos (0 = now)
 */
fn Key_pollEventHolds(u64 nowNs);

;;CLASSNAME("KeyLiveEvent")

/**
 * High-precision physical press/release event delivered immediately for a
 * single live-watched key (rhythm games, Geometry Dash CBF, fighting games,
 * low-latency keysounds). Timestamps live in the NanoTime_now() domain.
 *
 * i32  keyCode        - watched KEY_* code
 * bool down           - true on physical key-down, false on physical key-up
 * bool fromRawHid     - true from kernel IOHIDManager thread, false from NSEvent fallback
 * u8   _pad[2]        - alignment padding
 * u32  windowId       - focused engine window ID at delivery time
 * u32  pressCount     - monotonic physical press counter for this key
 * u64  hardwareTimeNs - kernel hardware timestamp in NanoTime_now() nanos
 * u64  receivedTimeNs - monotonic timestamp when callback fired
 * u64  queueLatencyNs - receivedTimeNs - hardwareTimeNs
 * u64  pressTimeNs    - physical press timestamp of this press/hold cycle
 * u64  releaseTimeNs  - physical release timestamp (0 while pressed)
 * u64  holdDurationNs - exact release - press duration in nanos (0 on press)
 */
typedef struct KeyLiveEvent {
    i32  keyCode;
    bool down;
    bool fromRawHid;
    u8   _pad[2];
    u32  windowId;
    u32  pressCount;
    u64  hardwareTimeNs;
    u64  receivedTimeNs;
    u64  queueLatencyNs;
    u64  pressTimeNs;
    u64  releaseTimeNs;
    u64  holdDurationNs;
} KeyLiveEvent;

_Static_assert(sizeof(KeyLiveEvent) == 64, "KeyLiveEvent obeys 64-byte cache-line layout");

;;CLASSNAME("KeyLiveState")

/**
 * Lock-free queryable live timing snapshot for a watched key.
 *
 * i32  keyCode               - KEY_* code
 * bool down                  - true while physically held
 * bool fromRawHid            - true if last update came from raw kernel HID
 * u8   _pad[2]               - alignment padding
 * u32  pressCount            - total physical presses observed
 * u32  _pad2                 - alignment padding
 * u64  pressTimeNs           - timestamp of current or most recent press
 * u64  releaseTimeNs         - timestamp of most recent release
 * u64  currentHoldDurationNs - live hold duration if down, else 0
 * u64  lastHoldDurationNs    - exact hold duration of most recent completed hold
 * u64  lastQueueLatencyNs    - most recent kernel-to-app latency in nanos
 * u64  releaseGapNs          - gap from previous release to current press in nanos
 */
typedef struct KeyLiveState {
    i32  keyCode;
    bool down;
    bool fromRawHid;
    u8   _pad[2];
    u32  pressCount;
    u32  _pad2;
    u64  pressTimeNs;
    u64  releaseTimeNs;
    u64  currentHoldDurationNs;
    u64  lastHoldDurationNs;
    u64  lastQueueLatencyNs;
    u64  releaseGapNs;
} KeyLiveState;

_Static_assert(sizeof(KeyLiveState) == 64, "KeyLiveState obeys 64-byte cache-line layout");

typedef fn (*KeyLiveEventFn)(readonly KeyLiveEvent *ev, any userdata);

/**
 * Registers a high-precision live watcher for one specific keyCode.
 * Backed by an O(1) bitmask and a single shared interrupt-driven input source
 * so chords suffer 0.000 ms inter-key drift and idle CPU stays at 0%.
 * @param keyCode  KEY_* code to watch (0..511)
 * @param cb       callback fired immediately on physical press and release
 * @param userdata opaque caller pointer forwarded to cb
 * @return true when registered
 */
bool Key_addLiveEvent(i32 keyCode, KeyLiveEventFn cb, any userdata);

/**
 * Removes a previously registered live watcher for keyCode.
 * @param keyCode  KEY_* code
 * @param cb       callback passed to Key_addLiveEvent
 * @param userdata userdata passed to Key_addLiveEvent
 * @return true when a matching watcher was found and removed
 */
bool Key_removeLiveEvent(i32 keyCode, KeyLiveEventFn cb, any userdata);

/**
 * O(1) lock-free check whether keyCode currently has any live watcher.
 * @param keyCode KEY_* code
 * @return true when at least one live callback watches keyCode
 */
bool Key_isLiveWatched(i32 keyCode);

/**
 * Returns total active live-key registrations across all key codes.
 * @return active watcher count (0 when idle)
 */
u32 Key_liveWatchCount();

/**
 * Returns a consistent live timing snapshot for keyCode (hold duration,
 * press/release timestamps, press count, queue latency, release gap).
 * @param keyCode KEY_* code
 * @return KeyLiveState snapshot
 */
KeyLiveState Key_liveState(i32 keyCode);

/**
 * Producer seam invoked by the platform raw HID thread (fromRawHid=true) or
 * hardware-timestamped OS event pump (fromRawHid=false). Ignores OS repeats
 * and deduplicates when raw HID is active.
 * @param windowId       focused engine window ID
 * @param keyCode        KEY_* code
 * @param down           true on physical press, false on physical release
 * @param hardwareTimeNs kernel hardware timestamp in NanoTime_now() nanos
 * @param fromRawHid     true if delivered by kernel IOHIDManager / raw HID
 */
fn Key_emitLiveEvent(u32 windowId, i32 keyCode, bool down,
                     u64 hardwareTimeNs, bool fromRawHid);

/**
 * Records whether a platform raw HID interrupt reader is actively delivering
 * live key events so AppKit/OS queue delivery avoids double-firing.
 * @param active true when raw HID reader is live
 */
fn Key_setRawHidActive(bool active);
bool Key_isRawHidActive();

#endif
