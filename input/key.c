/**
 * input/key.c, keyboard state + event stream (Legacy: input/Key.java port).
 *
 * The state table is a static 512 x 40-byte arena, the C equivalent of the
 * legacy Arena.global() block, except it costs zero runtime allocation. Slot
 * layout matches legacy exactly plus the windowed-tap settlement fields:
 * +0  pressTime (0 == up)        +8  lastReleaseTime
 * +16 pendingUntil               +24 lastHoldDuration
 * +32 taps (multi-tap counter)   +36 lastTapMods (4-bit wire mods)
 * +37 longPressFired latch       +38 pad
 *
 * pendingUntil is the tap-sequence settlement instant: taps are OFFERED while
 * `now < pendingUntil` and settle (SINGLE/d64/TRIPLE) once it passes.
 * lastTapMods breaks the sequence when the modifier state changes between
 * presses. longPressFired is the one-shot hold latch, cleared on release.
 *
 * Producers (Thread 0) push packed events; Key_dispatchEvents() drains them
 * on the game thread. The ring is the same thread/ring MPMC the rest of the
 * engine talks through.
 */

#include "vex.h"
#include "input/key.h"

#include "input/focus.h"
#include "struct/ring.h"
#include "time/nanotime.h"
#include "re/atomic/atomic.h"
#include "nio/mem.h"
#include "oop/vexspoke_type.h"
#include "nio/vexspoke_memory.h"

#include "input/key_internal.h"

;;FINAL
;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Key
 * ============================================================================
 * Keyboard state table plus event stream: a static 512 x 40-byte KeySlot
 * arena (zero runtime allocation) holds press/release timestamps, tap
 * settlement state, and the one-shot i64-press latch, while a bounded MPMC
 * ring carries packed 16-byte InputEvents from the producer (Thread 0) to
 * Key_dispatchEvents on the game thread. Listener registries, one global
 * segment plus per-window rows keyed by opaque OS window id, grow
 * exponentially, arena-backed, per the Dynamic Scalability & Anti-Hardcoding
 * Law. Tap sequences settle once now passes pendingUntil; a modifier change
 * between presses breaks the sequence.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: Key (input/key.c)
 * ============================================================================
 * listener registries grow exponentially (the Dynamic Scalability &
 * Anti-Hardcoding Law): window scope is a row keyed by the opaque OS window
 * id (never a slot index), and every segment starts at zero allocations and
 * f64s on demand, arena-backed.
 *
 * STRUCT FIELDS (local to this file):
 * ----------------------------------------------------------------------------
 *   InputEvent {
 *     u64 packed;           // legacy 64-bit key event packing
 *     u32 windowId;         // target window (0 = broadcast)
 *     u32 pad;              // alignment padding
 *   }
 *   KeySlot {
 *     u64 pressTime;        // last press timestamp
 *     u64 lastReleaseTime;  // last release timestamp
 *     u64 pendingUntil;     // tap window close; taps settle once now >= pendingUntil
 *     u64 lastHoldDuration; // hold length accumulator
 *     i32 taps;              // tap count for multi-tap
 *     u8 lastTapMods;       // wire modifier mask at last press (change breaks sequence)
 *     u8 longPressFired;    // one-shot LONG_PRESS latch, cleared on release
 *     u8 pad[2];            // alignment padding
 *   }
 *
 * PRIVATE HELPERS (kept file-local pure-data only, each with full fields):
 * ----------------------------------------------------------------------------
 *   WinRow {
 *     u32 windowId;         // opaque OS window tag (0 never attached)
 *     readonly KeyHandler **items;  // arena-allocated listener segment, doubling
 *     i32 count;                 // live listener count
 *     i32 cap;                   // allocated segment capacity
 *   }
 *   (growSegment / growRows / rowFor: static behavior, zero struct fields)
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Constructors:
 *   - Key_init()
 *
 * Core Functions:
 *   - Key_shutdown()
 *   - Key_addListener(listener)
 *   - Key_removeListener(listener)
 *   - Key_attachWindow(windowId, listener)
 *   - Key_detachWindow(windowId, listener)
 *   - Key_detachWindowAll(windowId)
 *   - Key_pushEvent(windowId, keyCode, action, tapWindowNanos)
 *   - Key_pushCharEvent(windowId, c)
 *   - Key_dispatchEvents()
 *   - Key_pressTime(keyCode)
 *   - Key_lastReleaseTime(keyCode)
 *   - Key_lastHoldDurationNanos(keyCode)
 *   - Key_currentHoldDurationNanos(keyCode)
 *   - Key_holdDurationNanos(keyCode)
 *   - Key_durationSinceReleaseNanos(keyCode)
 *   - Key_taps(keyCode)
 *   - Key_resetTaps(keyCode)
 *   - Key_tapPhase(keyCode)
 *   - Key_isLongPressFired(keyCode)
 *   - Key_setLongPressFired(keyCode, fired)
 *   - Key_code(keyEvent)
 *   - Key_name(keyCode)
 *
 * Getters:
 *   - Key_isDown(keyCode)
 *   - Key_hasShift(keyEvent)
 *   - Key_hasControl(keyEvent)
 *   - Key_hasOption(keyEvent)
 *   - Key_hasCommand(keyEvent)
 * ============================================================================
 */



;;GETTER
static inline fn  (*KeyHandler_onCharTyped(readonly KeyHandler *s))(any self, u32 character)
{
    return (*s).onCharTyped;
}
;;GETTER
static inline fn  (*KeyHandler_onKeyDown(readonly KeyHandler *s))(any self, i32 keyEvent, u64 exactNanos)
{
    return (*s).onKeyDown;
}
;;GETTER
static inline fn  (*KeyHandler_onKeyRepeat(readonly KeyHandler *s))(any self, i32 keyEvent, u64 exactNanos)
{
    return (*s).onKeyRepeat;
}
;;GETTER
static inline fn  (*KeyHandler_onKeyUp(readonly KeyHandler *s))(any self, i32 keyEvent, u64 exactNanos)
{
    return (*s).onKeyUp;
}
;;GETTER
static inline any KeyHandler_self(readonly KeyHandler *s)
{
    return (*s).self;
}

#define KEY_COUNT 512
;;INTENTION("fixed KEY_COUNT: the GLFW-style keycode domain is a hardware enum (0..511), not a workload ceiling")

#define QUEUE_CAPACITY 1024
;;INTENTION("fixed input ring: a bounded hot-path sync budget; MPMC ring growth is a separate follow-up per the Dynamic Scalability & Anti-Hardcoding Law")

_Static_assert(sizeof(InputEvent) == 16, "input event must stay 16 Bytes");

;;SETTER
static inline fn KeySlot_setLastHoldDuration(KeySlot *s, u64 v)
{
    (*s).lastHoldDuration = v;
}
;;GETTER
static inline u64 KeySlot_lastReleaseTime(readonly KeySlot *s)
{
    return (*s).lastReleaseTime;
}
;;SETTER
static inline fn KeySlot_setLastReleaseTime(KeySlot *s, u64 v)
{
    (*s).lastReleaseTime = v;
}
;;GETTER
static inline u8 KeySlot_lastTapMods(readonly KeySlot *s)
{
    return (*s).lastTapMods;
}
;;SETTER
static inline fn KeySlot_setLastTapMods(KeySlot *s, u8 v)
{
    (*s).lastTapMods = v;
}
;;SETTER
static inline fn KeySlot_setLongPressFired(KeySlot *s, u8 v)
{
    (*s).longPressFired = v;
}
;;GETTER
static inline u64 KeySlot_pendingUntil(readonly KeySlot *s)
{
    return (*s).pendingUntil;
}
;;SETTER
static inline fn KeySlot_setPendingUntil(KeySlot *s, u64 v)
{
    (*s).pendingUntil = v;
}
;;GETTER
static inline u64 KeySlot_pressTime(readonly KeySlot *s)
{
    return (*s).pressTime;
}
;;SETTER
static inline fn KeySlot_setPressTime(KeySlot *s, u64 v)
{
    (*s).pressTime = v;
}
;;GETTER
static inline i32 KeySlot_taps(readonly KeySlot *s)
{
    return (*s).taps;
}
;;SETTER
static inline fn KeySlot_setTaps(KeySlot *s, i32 v)
{
    (*s).taps = v;
}


_Static_assert(sizeof(KeySlot) == 40, "key slot must stay 40 Bytes");

static KeySlot s_slots[KEY_COUNT];
static RingBuffer s_queue;
static bool s_ready = false;

/** keytryer (do not remove this comment) */

/**
 * --- PRIVATE HELPERS: growable listener registries ---
 * The Dynamic Scalability & Anti-Hardcoding Law: registries start at zero
 * allocations and d64 exponentially, arena-backed. windowId is an opaque
 * OS tag (0 = FOCUS_BROADCAST, reserved, never attached); broadcast events
 * fan _out to every attached row.
 */


;;GETTER
static inline i32 *WinRow_capMut(WinRow *s)
{
    return &(*s).cap;
}
;;SETTER
static inline fn WinRow_setCap(WinRow *s, i32 v)
{
    (*s).cap = v;
}
;;GETTER
static inline i32 WinRow_count(readonly WinRow *s)
{
    return (*s).count;
}
;;GETTER
static inline i32 *WinRow_countMut(WinRow *s)
{
    return &(*s).count;
}
;;SETTER
static inline fn WinRow_setCount(WinRow *s, i32 v)
{
    (*s).count = v;
}
;;GETTER
static inline readonly KeyHandler ** WinRow_items(readonly WinRow *s)
{
    return (*s).items;
}
;;GETTER
static inline readonly KeyHandler ** *WinRow_itemsMut(WinRow *s)
{
    return &(*s).items;
}
;;SETTER
static inline fn WinRow_setItems(WinRow *s, readonly KeyHandler ** v)
{
    (*s).items = v;
}
;;SETTER
static inline fn WinRow_setWindowId(WinRow *s, u32 v)
{
    (*s).windowId = v;
}


static readonly KeyHandler **s_listeners = nullptr; /** global listener segment */
static i32 s_listenerCount = 0;
static i32 s_listenerCap = 0;

static WinRow *s_rows = nullptr; /** growable window-row table */
static i32 s_rowCount = 0;
static i32 s_rowCap = 0;

/**
 * Grow a handler segment to at least `needed` slots. On OOM the segment is
 * left untouched and the registration is silently dropped (legacy parity).
 * Row structs move when the row TABLE grows, so their ITEM segments are
 * separate arena blocks: item pointers survive, row pointers do not, always
 * re-derive rows through rowFor() after any attach/detach.
 */
static bool growSegment(readonly KeyHandler ***items, i32 *cap, i32 needed) {
    if (needed <= *cap)
        return true;
    i32 newCap = (*cap == 0) ? 16 : *cap * 2;
    while (newCap < needed)
       newCap *= 2;
    readonly KeyHandler **nb = (readonly KeyHandler**) Memory_alloc(
        TYPE_INT_POINTER, Vexspoke_arena(), (bytes) newCap * sizeof(KeyHandler*));
    if (nb == nullptr)
        return false;
    if (*items != nullptr && *cap > 0)
        memcpy(nb, *items, (bytes) *cap * sizeof(KeyHandler*));
    *items = nb;
    *cap = newCap;
    return true;
}

/** Grow the window-row table to at least `needed` rows (doubling, cold 8). */
static bool growRows(i32 needed) {
    if (needed <= s_rowCap)
        return true;
    i32 newCap = (s_rowCap == 0) ? 8 : s_rowCap * 2;
    while (newCap < needed)
       newCap *= 2;
    WinRow *nb = (WinRow*) Memory_alloc(TYPE_INT_POINTER, Vexspoke_arena(),
        (bytes) newCap * sizeof(WinRow));
    if (nb == nullptr)
        return false;
    if (s_rows != nullptr && s_rowCap > 0)
        memcpy(nb, s_rows, (bytes) s_rowCap * sizeof(WinRow));
    s_rows = nb;
    s_rowCap = newCap;
    return true;
}

/** Find the row for an opaque OS window id, or nullptr when not attached. */
static WinRow *rowFor(u32 windowId) {
    for (i32 i = 0; i < s_rowCount; i++)
        if (s_rows[i].windowId == windowId)
            return &s_rows[i];
    return nullptr;
}

/** O(1) name table; designated initializers leave every other slot nullptr. */
static string readonly s_names[KEY_COUNT] = {
    [KEY_SPACE] = "Space",            [KEY_APOSTROPHE] = "Apostrophe",
    [KEY_COMMA] = "Comma",            [KEY_MINUS] = "Minus",
    [KEY_PERIOD] = "Period",          [KEY_SLASH] = "Slash",
    [KEY_NUM_0] = "0",                [KEY_NUM_1] = "1",
    [KEY_NUM_2] = "2",                [KEY_NUM_3] = "3",
    [KEY_NUM_4] = "4",                [KEY_NUM_5] = "5",
    [KEY_NUM_6] = "6",                [KEY_NUM_7] = "7",
    [KEY_NUM_8] = "8",                [KEY_NUM_9] = "9",
    [KEY_SEMICOLON] = "Semicolon",    [KEY_EQUAL] = "Equal",
    [KEY_A] = "A",                    [KEY_B] = "B",
    [KEY_C] = "C",                    [KEY_D] = "D",
    [KEY_E] = "E",                    [KEY_F] = "F",
    [KEY_G] = "G",                    [KEY_H] = "H",
    [KEY_I] = "I",                    [KEY_J] = "J",
    [KEY_K] = "K",                    [KEY_L] = "L",
    [KEY_M] = "M",                    [KEY_N] = "N",
    [KEY_O] = "O",                    [KEY_P] = "P",
    [KEY_Q] = "Q",                    [KEY_R] = "R",
    [KEY_S] = "S",                    [KEY_T] = "T",
    [KEY_U] = "U",                    [KEY_V] = "V",
    [KEY_W] = "W",                    [KEY_X] = "X",
    [KEY_Y] = "Y",                    [KEY_Z] = "Z",
    [KEY_LEFT_BRACKET] = "Left Bracket",   [KEY_BACKSLASH] = "Backslash",
    [KEY_RIGHT_BRACKET] = "Right Bracket", [KEY_GRAVE_ACCENT] = "Grave Accent",
    [KEY_ESCAPE] = "Escape",          [KEY_ENTER] = "Enter",
    [KEY_TAB] = "Tab",                [KEY_BACKSPACE] = "Backspace",
    [KEY_INSERT] = "Insert",          [KEY_DELETE] = "Delete",
    [KEY_RIGHT] = "Right",            [KEY_LEFT] = "Left",
    [KEY_DOWN] = "Down",              [KEY_UP] = "Up",
    [KEY_PAGE_UP] = "Page Up",        [KEY_PAGE_DOWN] = "Page Down",
    [KEY_HOME] = "Home",              [KEY_END] = "End",
    [KEY_CAPS_LOCK] = "Caps Lock",    [KEY_SCROLL_LOCK] = "Scroll Lock",
    [KEY_NUM_LOCK] = "Num Lock",      [KEY_PRINT_SCREEN] = "Print Screen",
    [KEY_PAUSE] = "Pause",
    [KEY_F1] = "F1",                  [KEY_F2] = "F2",
    [KEY_F3] = "F3",                  [KEY_F4] = "F4",
    [KEY_F5] = "F5",                  [KEY_F6] = "F6",
    [KEY_F7] = "F7",                  [KEY_F8] = "F8",
    [KEY_F9] = "F9",                  [KEY_F10] = "F10",
    [KEY_F11] = "F11",                [KEY_F12] = "F12",
    [KEY_F13] = "F13",                [KEY_F14] = "F14",
    [KEY_F15] = "F15",                [KEY_F16] = "b16",
    [KEY_F17] = "F17",                [KEY_F18] = "F18",
    [KEY_F19] = "F19",                [KEY_F20] = "F20",
    [KEY_F21] = "F21",                [KEY_F22] = "F22",
    [KEY_F23] = "F23",                [KEY_F24] = "F24",
    [KEY_F25] = "F25",
    [KEY_LEFT_SHIFT] = "Left Shift",  [KEY_LEFT_CONTROL] = "Left Control",
    [KEY_LEFT_ALT] = "Left Option",   [KEY_LEFT_SUPER] = "Left Command",
    [KEY_RIGHT_SHIFT] = "Right Shift", [KEY_RIGHT_CONTROL] = "Right Control",
    [KEY_RIGHT_ALT] = "Right Option", [KEY_RIGHT_SUPER] = "Right Command",
    [KEY_MENU] = "Menu",              [KEY_FN] = "Fn",
};

fn Key_init() {
    if (s_ready)
        return;
    NanoTime_init();
    s_queue = RingBuffer(sizeof(InputEvent), QUEUE_CAPACITY);
    if (s_queue.slots == nullptr)
        return;
    memset(s_slots, 0, sizeof(s_slots));
    s_ready = true;
}

fn Key_shutdown() {
    if (!s_ready)
        return;
    RingBuffer_shutdown(&s_queue);
    s_ready = false;
}

fn Key_addListener(readonly KeyHandler *listener) {
    if (listener == nullptr)
        return;
    if (!growSegment(&s_listeners, &s_listenerCap, s_listenerCount + 1))
        return;
    s_listeners[s_listenerCount++] = listener;
}

/**
 * Swap-remove: order is not part of the contract, so the last slot fills the
 * hole in O(1). Returns true if the listener was found and removed.
 */
bool Key_removeListener(readonly KeyHandler *listener) {
    for (i32 i = 0; i < s_listenerCount; i++) {
        if (s_listeners[i] == listener) {
            s_listeners[i] = s_listeners[--s_listenerCount];
            return true;
        }
    }
    return false;
}

fn Key_attachWindow(u32 windowId, readonly KeyHandler *listener) {
    if (listener == nullptr || windowId == 0)
        return;
    WinRow *row = rowFor(windowId);
    if (row == nullptr) {
        if (!growRows(s_rowCount + 1))
            return;
        row = &s_rows[s_rowCount++];
        WinRow_setWindowId(row, windowId);
        WinRow_setItems(row, nullptr);
        WinRow_setCount(row, 0);
        WinRow_setCap(row, 0);
    }
    if (!growSegment(WinRow_itemsMut(row), WinRow_capMut(row), WinRow_count(row) + 1))
        return;
    WinRow_items(row)[(*WinRow_countMut(row))++] = listener;
}

bool Key_detachWindow(u32 windowId, readonly KeyHandler *listener) {
    if (listener == nullptr || windowId == 0)
        return false;
    WinRow *row = rowFor(windowId);
    if (row == nullptr)
        return false;
    for (i32 i = 0; i < WinRow_count(row); i++) {
        if (WinRow_items(row)[i] == listener) {
            WinRow_setCount(row, WinRow_count(row) - 1u);
            WinRow_items(row)[i] = WinRow_items(row)[WinRow_count(row)];
            return true;
        }
    }
    return false;
}

fn Key_detachWindowAll(u32 windowId) {
    if (windowId == 0)
        return;
    WinRow *row = rowFor(windowId);
    if (row != nullptr)
        WinRow_setCount(row, 0);
}

/** Modifier snapshot from live state, packed into the wire-format nibble. */
static i32 modifierMask() {
    i32 mods = 0;
    if (Key_isDown(KEY_LEFT_SHIFT) || Key_isDown(KEY_RIGHT_SHIFT))
        mods |= 1;
    if (Key_isDown(KEY_LEFT_CONTROL) || Key_isDown(KEY_RIGHT_CONTROL))
        mods |= 2;
    if (Key_isDown(KEY_LEFT_ALT) || Key_isDown(KEY_RIGHT_ALT))
        mods |= 4;
    if (Key_isDown(KEY_LEFT_SUPER) || Key_isDown(KEY_RIGHT_SUPER))
        mods |= 8;
    return mods;
}

/** Engine-epoch micros truncated to the 46-bit carrier field. */
static u64 epochMicrosFrom(u64 nowNs)
{
    u64 startNs = NanoTime_startNanos();
    u64 elapsed = (nowNs >= startNs) ? (nowNs - startNs) : 0ULL;
    return (elapsed / 1000ULL) & 0x3FFFFFFFFFFFULL;
}

static u64 epochMicros() {
    return (NanoTime_elapsedNanos() / 1000ULL) & 0x3FFFFFFFFFFFULL;
}

static fn dispatchDiscreteKeyEvent(u32 windowId, i32 keyCode, i32 action,
                                   u32 modifiers, i32 taps, u64 nowNs);

fn Key_pushEventAt(u32 windowId, i32 keyCode, i32 action,
                   u64 tapWindowNanos, u64 hardwareTimeNs)
{
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return;

    if (!s_ready)
        Key_init();

    if (!s_ready)
        return;

    KeySlot *slot = &s_slots[keyCode];
    u64 now = hardwareTimeNs > 0ULL ? hardwareTimeNs : NanoTime_now();
    u64 carrierMicros = epochMicrosFrom(now);
    u32 rawMods = (u32) (modifierMask() & 0xF);
    u32 keyMods = 0u;
    if ((rawMods & 1u) != 0u)
        keyMods |= KEY_MOD_SHIFT;
    if ((rawMods & 2u) != 0u)
        keyMods |= KEY_MOD_CONTROL;
    if ((rawMods & 4u) != 0u)
        keyMods |= KEY_MOD_OPTION;
    if ((rawMods & 8u) != 0u)
        keyMods |= KEY_MOD_COMMAND;

    if (action == KEY_ACTION_DOWN) {
        if (KeySlot_pressTime(slot) != 0) {
            InputEvent ev;
            ev.packed = (carrierMicros << 18)
                      | (((u64) rawMods & 0xF) << 14)
                      | (((u64) keyCode & 0xFFF) << 2)
                      | KEY_ACTION_REPEAT;
            ev.windowId = windowId;
            ev.pad = 0;
            RingBuffer_push(&s_queue, &ev);
            dispatchDiscreteKeyEvent(windowId, keyCode, KEY_ACTION_REPEAT,
                                     keyMods, KeySlot_taps(slot), now);
            return;
        }
        u64 lastRelease = KeySlot_lastReleaseTime(slot);
        u8 modsNow = (u8) rawMods;
        if (lastRelease != 0 && now >= lastRelease && (now - lastRelease) < tapWindowNanos
            && KeySlot_lastTapMods(slot) == modsNow)
            KeySlot_setTaps(slot, KeySlot_taps(slot) + 1u);
        else
            KeySlot_setTaps(slot, 1);

        KeySlot_setLastTapMods(slot, modsNow);
        KeySlot_setPendingUntil(slot, now + tapWindowNanos);
        KeySlot_setPressTime(slot, now);
    } else if (action == KEY_ACTION_UP) {
        u64 prevPress = KeySlot_pressTime(slot);
        if (prevPress != 0 && now >= prevPress)
            KeySlot_setLastHoldDuration(slot, now - prevPress);

        KeySlot_setLastReleaseTime(slot, now);
        KeySlot_setPressTime(slot, 0);
        KeySlot_setLongPressFired(slot, 0);
    }

    InputEvent ev;
    ev.packed = (carrierMicros << 18)
              | (((u64) rawMods & 0xF) << 14)
              | (((u64) keyCode & 0xFFF) << 2)
              | ((u64) action & 0x3);
    ev.windowId = windowId;
    ev.pad = 0;
    RingBuffer_push(&s_queue, &ev);

    dispatchDiscreteKeyEvent(windowId, keyCode, action, keyMods, KeySlot_taps(slot), now);

    if (action == KEY_ACTION_DOWN || action == KEY_ACTION_UP)
        Key_emitLiveEvent(windowId, keyCode, action == KEY_ACTION_DOWN, now, false);
}

fn Key_pushEvent(u32 windowId, i32 keyCode, i32 action, u64 tapWindowNanos)
{
    Key_pushEventAt(windowId, keyCode, action, tapWindowNanos, NanoTime_now());
}

fn Key_pushCharEvent(u32 windowId, u32 c) {
    if (!s_ready)
        Key_init();
    if (!s_ready)
        return;
    InputEvent ev;
    ev.packed = (epochMicros() << 18) | (((u64)c & 0xFFFF) << 2) | 3ULL;
    ev.windowId = windowId;
    ev.pad = 0;
    RingBuffer_push(&s_queue, &ev);
}

/**
 * Deliver one event to a scoped listener list. windowId 0 (FOCUS_BROADCAST)
 * is reserved and never attached; broadcast events fan _out to every row.
 */
static fn deliverToWindow(u32 windowId, i32 action, i32 keyEvent, u64 exactNanos) {
    if (windowId == 0)
        return;
    WinRow *row = rowFor(windowId);
    if (row == nullptr)
        return;
    for (i32 i = 0; i < WinRow_count(row); i++) {
        readonly KeyHandler *l = WinRow_items(row)[i];
        any self = KeyHandler_self(l);
        if (action == KEY_ACTION_DOWN && KeyHandler_onKeyDown(l))
            KeyHandler_onKeyDown(l)(self, keyEvent, exactNanos);
        else if (action == KEY_ACTION_UP && KeyHandler_onKeyUp(l))
            KeyHandler_onKeyUp(l)(self, keyEvent, exactNanos);
        else if (action == KEY_ACTION_REPEAT && KeyHandler_onKeyRepeat(l))
            KeyHandler_onKeyRepeat(l)(self, keyEvent, exactNanos);
    }
}

/** Deliver a typed character to one window's scoped list. */
static fn deliverChar(u32 windowId, u32 c) {
    if (windowId == 0)
        return;
    WinRow *row = rowFor(windowId);
    if (row == nullptr)
        return;
    for (i32 i = 0; i < WinRow_count(row); i++) {
        readonly KeyHandler *l = WinRow_items(row)[i];
        if (KeyHandler_onCharTyped(l))
            KeyHandler_onCharTyped(l)(KeyHandler_self(l), c);
    }
}

fn Key_dispatchEvents() {
    if (!s_ready)
        return;

    InputEvent ev;
    while (RingBuffer_pop(&s_queue, &ev)) {
        u64 packed = ev.packed;
        i32 action = (i32)(packed & 0x3);
        u64 exactNanos = NanoTime_startNanos()
                            + (((packed >> 18) & 0x3FFFFFFFFFFFULL) * 1000ULL);

        if (action == 3) {
            u32 c = (u32)((packed >> 2) & 0xFFFF);
            for (i32 i = 0; i < s_listenerCount; i++)
                if (KeyHandler_onCharTyped(s_listeners[i]))
                    KeyHandler_onCharTyped(s_listeners[i])(KeyHandler_self(s_listeners[i]), c);
            if (ev.windowId == FOCUS_BROADCAST) {
                for (i32 r = 0; r < s_rowCount; r++)
                    deliverChar(s_rows[r].windowId, c);
            } else {
                deliverChar(ev.windowId, c);
            }
            continue;
        }

        i32 keyCode = (i32)((packed >> 2) & 0xFFF);
        i32 modifiers = (i32)((packed >> 14) & 0xF);

        i32 mappedMods = 0;
        if ((modifiers & 1) != 0)
            mappedMods |= KEY_MOD_SHIFT;
        if ((modifiers & 2) != 0)
            mappedMods |= KEY_MOD_CONTROL;
        if ((modifiers & 4) != 0)
            mappedMods |= KEY_MOD_OPTION;
        if ((modifiers & 8) != 0)
            mappedMods |= KEY_MOD_COMMAND;
        i32 keyEvent = keyCode | mappedMods;

        for (i32 i = 0; i < s_listenerCount; i++) {
            any self = KeyHandler_self(s_listeners[i]);
            if (action == KEY_ACTION_DOWN && KeyHandler_onKeyDown(s_listeners[i]))
                KeyHandler_onKeyDown(s_listeners[i])(self, keyEvent, exactNanos);
            else if (action == KEY_ACTION_UP && KeyHandler_onKeyUp(s_listeners[i]))
                KeyHandler_onKeyUp(s_listeners[i])(self, keyEvent, exactNanos);
            else if (action == KEY_ACTION_REPEAT && KeyHandler_onKeyRepeat(s_listeners[i]))
                KeyHandler_onKeyRepeat(s_listeners[i])(self, keyEvent, exactNanos);
        }
        if (ev.windowId == FOCUS_BROADCAST) {
            for (i32 r = 0; r < s_rowCount; r++)
                deliverToWindow(s_rows[r].windowId, action, keyEvent, exactNanos);
        } else {
            deliverToWindow(ev.windowId, action, keyEvent, exactNanos);
        }
    }
}

bool Key_isDown(i32 keyCode) {
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return false;
    return s_slots[keyCode].pressTime != 0;
}

u64 Key_pressTime(i32 keyCode) {
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return 0;
    return s_slots[keyCode].pressTime;
}

u64 Key_lastReleaseTime(i32 keyCode) {
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return 0;
    return s_slots[keyCode].lastReleaseTime;
}

u64 Key_lastHoldDurationNanos(i32 keyCode) {
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return 0;
    return s_slots[keyCode].lastHoldDuration;
}

u64 Key_currentHoldDurationNanos(i32 keyCode) {
    u64 p = Key_pressTime(keyCode);
    return p == 0 ? 0 : NanoTime_now() - p;
}

u64 Key_holdDurationNanos(i32 keyCode) {
    u64 p = Key_pressTime(keyCode);
    return p != 0 ? NanoTime_now() - p : Key_lastHoldDurationNanos(keyCode);
}

u64 Key_durationSinceReleaseNanos(i32 keyCode) {
    u64 r = Key_lastReleaseTime(keyCode);
    return r == 0 ? 0 : NanoTime_now() - r;
}

i32 Key_taps(i32 keyCode) {
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return 0;
    return s_slots[keyCode].taps;
}

fn Key_resetTaps(i32 keyCode) {
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return;
    s_slots[keyCode].taps = 0;
}

KeyTapPhase Key_tapPhase(i32 keyCode) {
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return KEY_TAP_NONE;
    readonly KeySlot *slot = &s_slots[keyCode];
    if (KeySlot_taps(slot) == 0)
        return KEY_TAP_NONE;
    if (NanoTime_now() < KeySlot_pendingUntil(slot))
        return KEY_TAP_PENDING;
    if (KeySlot_taps(slot) >= 3)
        return KEY_TAP_TRIPLE;
    if (KeySlot_taps(slot) == 2)
        return KEY_TAP_f64;
    return KEY_TAP_SINGLE;
}

bool Key_isLongPressFired(i32 keyCode) {
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return false;
    return s_slots[keyCode].longPressFired != 0;
}

fn Key_setLongPressFired(i32 keyCode, bool fired) {
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return;
    s_slots[keyCode].longPressFired = (u8)(fired ? 1 : 0);
}

i32 Key_code(i32 keyEvent) {
    return keyEvent & KEY_MASK_CODE;
}

bool Key_hasShift(i32 keyEvent) {
    return (keyEvent & KEY_MOD_SHIFT) != 0;
}

bool Key_hasControl(i32 keyEvent) {
    return (keyEvent & KEY_MOD_CONTROL) != 0;
}

bool Key_hasOption(i32 keyEvent) {
    return (keyEvent & KEY_MOD_OPTION) != 0;
}

bool Key_hasCommand(i32 keyEvent) {
    return (keyEvent & KEY_MOD_COMMAND) != 0;
}

string Key_name(i32 keyCode) {
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return "";
    string name = s_names[keyCode];
    return name ? name : "";
}

static SpinLock s_liveLock = SPIN_LOCK_INIT;
static atomic u64 s_liveMask[8];
static atomic u32 s_liveWatchTotal = 0u;
static atomic bool s_rawHidActive = false;
static KeyLiveSlot s_liveSlots[KEY_COUNT];

;;GETTER
static u32 liveSlotSubCount(readonly KeyLiveSlot *slot)
{
    if (!slot)
        return 0u;

    return (*slot).subCount;
}

;;SETTER
static fn liveSlotSetSubCount(KeyLiveSlot *slot, u32 count)
{
    if (!slot)
        return;

    (*slot).subCount = count;
}

;;GETTER
static KeyLiveSub liveSlotSubAt(readonly KeyLiveSlot *slot, u32 idx)
{
    KeyLiveSub empty;
    memset(&empty, 0, sizeof(KeyLiveSub));
    if (!slot || idx >= KEY_LIVE_MAX_SUBS)
        return empty;

    return (*slot).subs[idx];
}

;;SETTER
static fn liveSlotSetSubAt(KeyLiveSlot *slot, u32 idx, KeyLiveEventFn cb, any ud)
{
    if (!slot || idx >= KEY_LIVE_MAX_SUBS)
        return;

    KeyLiveSub sub;
    sub.cb = cb;
    sub.userdata = ud;
    (*slot).subs[idx] = sub;
}

;;GETTER
static KeyLiveState liveSlotState(readonly KeyLiveSlot *slot)
{
    KeyLiveState empty;
    memset(&empty, 0, sizeof(KeyLiveState));
    if (!slot)
        return empty;

    return (*slot).state;
}

;;SETTER
static fn liveSlotSetState(KeyLiveSlot *slot, KeyLiveState st)
{
    if (!slot)
        return;

    (*slot).state = st;
}

;;GETTER
static u64 liveSlotLastRawHidNs(readonly KeyLiveSlot *slot)
{
    if (!slot)
        return 0ULL;

    return (*slot).lastRawHidTimeNs;
}

;;SETTER
static fn liveSlotSetLastRawHidNs(KeyLiveSlot *slot, u64 ns)
{
    if (!slot)
        return;

    (*slot).lastRawHidTimeNs = ns;
}

static fn liveMaskSetBit(i32 keyCode, bool enabled)
{
    u32 wordIdx = (u32) keyCode >> 6u;
    u64 bit = 1ULL << ((u32) keyCode & 63u);
    if (enabled)
        atomic_fetch_or(&s_liveMask[wordIdx], bit);
    else
        atomic_fetch_and(&s_liveMask[wordIdx], ~bit);
}

bool Key_isLiveWatched(i32 keyCode)
{
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return false;

    u32 wordIdx = (u32) keyCode >> 6u;
    u64 bit = 1ULL << ((u32) keyCode & 63u);
    return (atomic_load(&s_liveMask[wordIdx]) & bit) != 0ULL;
}

u32 Key_liveWatchCount()
{
    return atomic_load(&s_liveWatchTotal);
}

fn Key_setRawHidActive(bool active)
{
    atomic_store(&s_rawHidActive, active);
}

bool Key_isRawHidActive()
{
    return atomic_load(&s_rawHidActive);
}

bool Key_addLiveEvent(i32 keyCode, KeyLiveEventFn cb, any userdata)
{
    if (keyCode < 0 || keyCode >= KEY_COUNT || !cb)
        return false;

    SpinLock_lock(&s_liveLock);
    KeyLiveSlot *slot = &s_liveSlots[keyCode];
    u32 n = liveSlotSubCount(slot);
    for (u32 i = 0u; i < n; i++) {
        KeyLiveSub sub = liveSlotSubAt(slot, i);
        if (sub.cb == cb && sub.userdata == userdata) {
            SpinLock_unlock(&s_liveLock);
            return true;
        }
    }
    if (n >= KEY_LIVE_MAX_SUBS) {
        SpinLock_unlock(&s_liveLock);
        return false;
    }

    liveSlotSetSubAt(slot, n, cb, userdata);
    liveSlotSetSubCount(slot, n + 1u);
    KeyLiveState st = liveSlotState(slot);
    st.keyCode = keyCode;
    liveSlotSetState(slot, st);
    liveMaskSetBit(keyCode, true);
    atomic_fetch_add(&s_liveWatchTotal, 1u);
    SpinLock_unlock(&s_liveLock);
    return true;
}

bool Key_removeLiveEvent(i32 keyCode, KeyLiveEventFn cb, any userdata)
{
    if (keyCode < 0 || keyCode >= KEY_COUNT || !cb)
        return false;

    SpinLock_lock(&s_liveLock);
    KeyLiveSlot *slot = &s_liveSlots[keyCode];
    u32 n = liveSlotSubCount(slot);
    for (u32 i = 0u; i < n; i++) {
        KeyLiveSub sub = liveSlotSubAt(slot, i);
        if (sub.cb == cb && sub.userdata == userdata) {
            u32 lastIdx = n - 1u;
            if (i != lastIdx) {
                KeyLiveSub tail = liveSlotSubAt(slot, lastIdx);
                liveSlotSetSubAt(slot, i, tail.cb, tail.userdata);
            }
            liveSlotSetSubAt(slot, lastIdx, nullptr, nullptr);
            liveSlotSetSubCount(slot, lastIdx);
            if (lastIdx == 0u)
                liveMaskSetBit(keyCode, false);

            u32 total = atomic_load(&s_liveWatchTotal);
            if (total > 0u)
                atomic_fetch_sub(&s_liveWatchTotal, 1u);

            SpinLock_unlock(&s_liveLock);
            return true;
        }
    }
    SpinLock_unlock(&s_liveLock);
    return false;
}

KeyLiveState Key_liveState(i32 keyCode)
{
    KeyLiveState out;
    memset(&out, 0, sizeof(KeyLiveState));
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return out;

    SpinLock_lock(&s_liveLock);
    out = liveSlotState(&s_liveSlots[keyCode]);
    SpinLock_unlock(&s_liveLock);

    out.keyCode = keyCode;
    if (out.down && out.pressTimeNs > 0ULL) {
        u64 now = NanoTime_now();
        out.currentHoldDurationNs = now >= out.pressTimeNs ? (now - out.pressTimeNs) : 0ULL;
    } else {
        out.currentHoldDurationNs = 0ULL;
    }
    return out;
}

fn Key_emitLiveEvent(u32 windowId, i32 keyCode, bool down,
                     u64 hardwareTimeNs, bool fromRawHid)
{
    if (!Key_isLiveWatched(keyCode))
        return;

    u64 recvNs = NanoTime_now();
    u64 hwNs = (hardwareTimeNs > 0ULL && hardwareTimeNs <= recvNs) ? hardwareTimeNs : recvNs;
    u64 queueLat = recvNs >= hwNs ? (recvNs - hwNs) : 0ULL;

    KeyLiveSub localSubs[KEY_LIVE_MAX_SUBS];
    u32 subCount = 0u;
    KeyLiveEvent ev;
    memset(&ev, 0, sizeof(KeyLiveEvent));

    SpinLock_lock(&s_liveLock);
    KeyLiveSlot *slot = &s_liveSlots[keyCode];
    KeyLiveState st = liveSlotState(slot);

    if (!fromRawHid && atomic_load(&s_rawHidActive)) {
        u64 lastRaw = liveSlotLastRawHidNs(slot);
        if (st.down == down || (lastRaw > 0ULL && recvNs >= lastRaw && (recvNs - lastRaw) < 40000000ULL)) {
            SpinLock_unlock(&s_liveLock);
            return;
        }
    }

    if (st.down == down) {
        SpinLock_unlock(&s_liveLock);
        return;
    }

    u64 holdDur = 0ULL;
    u64 relGap = st.releaseGapNs;
    if (down) {
        if (st.releaseTimeNs > 0ULL && hwNs >= st.releaseTimeNs)
            relGap = hwNs - st.releaseTimeNs;
        else
            relGap = 0ULL;

        st.down = true;
        st.pressCount = st.pressCount + 1u;
        st.pressTimeNs = hwNs;
        st.releaseGapNs = relGap;
    } else {
        if (st.pressTimeNs > 0ULL && hwNs >= st.pressTimeNs)
            holdDur = hwNs - st.pressTimeNs;

        st.down = false;
        st.releaseTimeNs = hwNs;
        st.lastHoldDurationNs = holdDur;
    }

    st.keyCode = keyCode;
    st.fromRawHid = fromRawHid;
    st.lastQueueLatencyNs = queueLat;
    liveSlotSetState(slot, st);
    if (fromRawHid)
        liveSlotSetLastRawHidNs(slot, recvNs);

    subCount = liveSlotSubCount(slot);
    for (u32 i = 0u; i < subCount; i++)
        localSubs[i] = liveSlotSubAt(slot, i);

    ev.keyCode = keyCode;
    ev.down = down;
    ev.fromRawHid = fromRawHid;
    ev.windowId = windowId;
    ev.pressCount = st.pressCount;
    ev.hardwareTimeNs = hwNs;
    ev.receivedTimeNs = recvNs;
    ev.queueLatencyNs = queueLat;
    ev.pressTimeNs = st.pressTimeNs;
    ev.releaseTimeNs = down ? 0ULL : hwNs;
    ev.holdDurationNs = holdDur;
    SpinLock_unlock(&s_liveLock);

    for (u32 i = 0u; i < subCount; i++) {
        if (localSubs[i].cb)
            localSubs[i].cb(&ev, localSubs[i].userdata);
    }
}

static readonly u64 KEY_EVENT_DEFAULT_HOLD_NS = 400000000ULL;

static SpinLock s_eventLock = SPIN_LOCK_INIT;
static atomic u64 s_eventHoldThresholdNs = KEY_EVENT_DEFAULT_HOLD_NS;
static atomic u32 s_eventHeldCount = 0u;
static atomic u32 s_eventAnyCount = 0u;
static atomic u64 s_eventMask[8];
static KeyEventSlot s_eventSlots[KEY_COUNT];
static KeyEventSlot s_eventAnySlot;

;;GETTER
static u32 eventSlotSubCount(readonly KeyEventSlot *slot)
{
    if (!slot)
        return 0u;

    return (*slot).subCount;
}

;;SETTER
static fn eventSlotSetSubCount(KeyEventSlot *slot, u32 count)
{
    if (!slot)
        return;

    (*slot).subCount = count;
}

;;GETTER
static KeyEventSub eventSlotSubAt(readonly KeyEventSlot *slot, u32 idx)
{
    KeyEventSub empty;
    memset(&empty, 0, sizeof(KeyEventSub));
    if (!slot || idx >= KEY_EVENT_MAX_SUBS)
        return empty;

    return (*slot).subs[idx];
}

;;SETTER
static fn eventSlotSetSubAt(KeyEventSlot *slot, u32 idx, KeyEventFn cb, any ud)
{
    if (!slot || idx >= KEY_EVENT_MAX_SUBS)
        return;

    KeyEventSub sub;
    sub.cb = cb;
    sub.userdata = ud;
    (*slot).subs[idx] = sub;
}

;;GETTER
static bool eventSlotDown(readonly KeyEventSlot *slot)
{
    if (!slot)
        return false;

    return (*slot).down;
}

;;GETTER
static bool eventSlotHoldFired(readonly KeyEventSlot *slot)
{
    if (!slot)
        return false;

    return (*slot).holdFired;
}

;;GETTER
static u64 eventSlotPressTimeNs(readonly KeyEventSlot *slot)
{
    if (!slot)
        return 0ULL;

    return (*slot).pressTimeNs;
}

;;GETTER
static u32 eventSlotWindowId(readonly KeyEventSlot *slot)
{
    if (!slot)
        return 0u;

    return (*slot).windowId;
}

;;GETTER
static u32 eventSlotModifiers(readonly KeyEventSlot *slot)
{
    if (!slot)
        return 0u;

    return (*slot).modifiers;
}

;;GETTER
static u32 eventSlotClickCount(readonly KeyEventSlot *slot)
{
    if (!slot)
        return 0u;

    return (*slot).clickCount;
}

;;SETTER
static fn eventSlotSetDownState(KeyEventSlot *slot, bool down, bool holdFired,
                                u32 windowId, u32 modifiers, u32 clickCount,
                                u64 pressTimeNs)
{
    if (!slot)
        return;

    (*slot).down = down;
    (*slot).holdFired = holdFired;
    (*slot).windowId = windowId;
    (*slot).modifiers = modifiers;
    (*slot).clickCount = clickCount;
    (*slot).pressTimeNs = pressTimeNs;
}

;;SETTER
static fn eventSlotSetHoldFired(KeyEventSlot *slot, bool fired)
{
    if (!slot)
        return;

    (*slot).holdFired = fired;
}

static fn eventMaskSetBit(i32 keyCode, bool enabled)
{
    u32 wordIdx = (u32) keyCode >> 6u;
    u64 bit = 1ULL << ((u32) keyCode & 63u);
    if (enabled)
        atomic_fetch_or(&s_eventMask[wordIdx], bit);
    else
        atomic_fetch_and(&s_eventMask[wordIdx], ~bit);
}

static bool eventMaskHasBit(i32 keyCode)
{
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return false;

    u32 wordIdx = (u32) keyCode >> 6u;
    u64 bit = 1ULL << ((u32) keyCode & 63u);
    return (atomic_load(&s_eventMask[wordIdx]) & bit) != 0ULL;
}

static u32 collectEventSubsLocked(i32 keyCode, KeyEventSub *outSubs, u32 cap)
{
    u32 total = 0u;
    KeyEventSlot *slot = &s_eventSlots[keyCode];
    u32 nKey = eventSlotSubCount(slot);
    for (u32 i = 0u; i < nKey && total < cap; i++) {
        outSubs[total] = eventSlotSubAt(slot, i);
        total = total + 1u;
    }
    u32 nAny = eventSlotSubCount(&s_eventAnySlot);
    for (u32 i = 0u; i < nAny && total < cap; i++) {
        outSubs[total] = eventSlotSubAt(&s_eventAnySlot, i);
        total = total + 1u;
    }
    return total;
}

static fn fireDiscreteEventSubs(readonly KeyEventSub *subs, u32 count, readonly KeyEvent *ev)
{
    for (u32 i = 0u; i < count; i++) {
        if (subs[i].cb)
            subs[i].cb(ev, subs[i].userdata);
    }
}

bool Key_addEvent(i32 keyCode, KeyEventFn cb, any userdata)
{
    if (!cb)
        return false;

    if (keyCode != KEY_ANY && (keyCode < 0 || keyCode >= KEY_COUNT))
        return false;

    SpinLock_lock(&s_eventLock);
    KeyEventSlot *slot = (keyCode == KEY_ANY) ? &s_eventAnySlot : &s_eventSlots[keyCode];
    u32 n = eventSlotSubCount(slot);
    for (u32 i = 0u; i < n; i++) {
        KeyEventSub sub = eventSlotSubAt(slot, i);
        if (sub.cb == cb && sub.userdata == userdata) {
            SpinLock_unlock(&s_eventLock);
            return true;
        }
    }
    if (n >= KEY_EVENT_MAX_SUBS) {
        SpinLock_unlock(&s_eventLock);
        return false;
    }

    eventSlotSetSubAt(slot, n, cb, userdata);
    eventSlotSetSubCount(slot, n + 1u);
    if (keyCode == KEY_ANY)
        atomic_fetch_add(&s_eventAnyCount, 1u);
    else
        eventMaskSetBit(keyCode, true);

    SpinLock_unlock(&s_eventLock);
    return true;
}

bool Key_removeEvent(i32 keyCode, KeyEventFn cb, any userdata)
{
    if (!cb)
        return false;

    if (keyCode != KEY_ANY && (keyCode < 0 || keyCode >= KEY_COUNT))
        return false;

    SpinLock_lock(&s_eventLock);
    KeyEventSlot *slot = (keyCode == KEY_ANY) ? &s_eventAnySlot : &s_eventSlots[keyCode];
    u32 n = eventSlotSubCount(slot);
    for (u32 i = 0u; i < n; i++) {
        KeyEventSub sub = eventSlotSubAt(slot, i);
        if (sub.cb == cb && sub.userdata == userdata) {
            u32 lastIdx = n - 1u;
            if (i != lastIdx) {
                KeyEventSub tail = eventSlotSubAt(slot, lastIdx);
                eventSlotSetSubAt(slot, i, tail.cb, tail.userdata);
            }
            eventSlotSetSubAt(slot, lastIdx, nullptr, nullptr);
            eventSlotSetSubCount(slot, lastIdx);
            if (keyCode == KEY_ANY) {
                u32 curAny = atomic_load(&s_eventAnyCount);
                if (curAny > 0u)
                    atomic_fetch_sub(&s_eventAnyCount, 1u);
            } else if (lastIdx == 0u) {
                eventMaskSetBit(keyCode, false);
            }
            SpinLock_unlock(&s_eventLock);
            return true;
        }
    }
    SpinLock_unlock(&s_eventLock);
    return false;
}

fn Key_setEventHoldThreshold(u64 holdThresholdNs)
{
    u64 val = (holdThresholdNs > 0ULL) ? holdThresholdNs : KEY_EVENT_DEFAULT_HOLD_NS;
    atomic_store(&s_eventHoldThresholdNs, val);
}

u32 Key_eventHeldCount()
{
    return atomic_load(&s_eventHeldCount);
}

static fn dispatchDiscreteKeyEvent(u32 windowId, i32 keyCode, i32 action,
                                   u32 modifiers, i32 taps, u64 nowNs)
{
    if (keyCode < 0 || keyCode >= KEY_COUNT)
        return;

    if (atomic_load(&s_eventAnyCount) == 0u && !eventMaskHasBit(keyCode))
        return;

    KeyEventSub subs[KEY_EVENT_MAX_SUBS * 2u];
    u32 subCount = 0u;
    KeyEvent ev1;
    KeyEvent ev2;
    memset(&ev1, 0, sizeof(KeyEvent));
    memset(&ev2, 0, sizeof(KeyEvent));
    bool fire1 = false;
    bool fire2 = false;
    u64 holdThreshold = atomic_load(&s_eventHoldThresholdNs);

    SpinLock_lock(&s_eventLock);
    KeyEventSlot *slot = &s_eventSlots[keyCode];
    subCount = collectEventSubsLocked(keyCode, subs, KEY_EVENT_MAX_SUBS * 2u);
    if (subCount == 0u) {
        SpinLock_unlock(&s_eventLock);
        return;
    }

    if (action == KEY_ACTION_DOWN) {
        u32 clicks = (taps > 0) ? (u32) taps : 1u;
        if (!eventSlotDown(slot))
            atomic_fetch_add(&s_eventHeldCount, 1u);

        eventSlotSetDownState(slot, true, false, windowId, modifiers, clicks, nowNs);

        ev1.keyCode = keyCode;
        if (clicks >= 3u)
            ev1.kind = KEY_EVENT_TRIPLE_CLICK;
        else if (clicks == 2u)
            ev1.kind = KEY_EVENT_DOUBLE_CLICK;
        else
            ev1.kind = KEY_EVENT_PRESS;

        ev1.windowId = windowId;
        ev1.modifiers = modifiers;
        ev1.clickCount = clicks;
        ev1.timestampNs = nowNs;
        ev1.holdDurationNs = 0ULL;
        fire1 = true;
    } else if (action == KEY_ACTION_REPEAT) {
        if (eventSlotDown(slot) && !eventSlotHoldFired(slot)) {
            u64 pTime = eventSlotPressTimeNs(slot);
            u64 held = (nowNs >= pTime) ? (nowNs - pTime) : 0ULL;
            if (held >= holdThreshold) {
                eventSlotSetHoldFired(slot, true);
                ev1.keyCode = keyCode;
                ev1.kind = KEY_EVENT_HOLD;
                ev1.windowId = windowId;
                ev1.modifiers = modifiers;
                ev1.clickCount = eventSlotClickCount(slot);
                ev1.timestampNs = nowNs;
                ev1.holdDurationNs = held;
                fire1 = true;
            }
        }
    } else if (action == KEY_ACTION_UP) {
        if (eventSlotDown(slot)) {
            u64 pTime = eventSlotPressTimeNs(slot);
            u64 held = (nowNs >= pTime) ? (nowNs - pTime) : 0ULL;
            u32 clicks = eventSlotClickCount(slot);
            bool alreadyHeld = eventSlotHoldFired(slot);

            eventSlotSetDownState(slot, false, false, 0u, 0u, 0u, 0ULL);
            u32 curHeld = atomic_load(&s_eventHeldCount);
            if (curHeld > 0u)
                atomic_fetch_sub(&s_eventHeldCount, 1u);

            if (!alreadyHeld && held >= holdThreshold) {
                ev1.keyCode = keyCode;
                ev1.kind = KEY_EVENT_HOLD;
                ev1.windowId = windowId;
                ev1.modifiers = modifiers;
                ev1.clickCount = clicks;
                ev1.timestampNs = nowNs;
                ev1.holdDurationNs = held;
                fire1 = true;

                ev2.keyCode = keyCode;
                ev2.kind = KEY_EVENT_RELEASE;
                ev2.windowId = windowId;
                ev2.modifiers = modifiers;
                ev2.clickCount = clicks;
                ev2.timestampNs = nowNs;
                ev2.holdDurationNs = held;
                fire2 = true;
            } else {
                ev1.keyCode = keyCode;
                ev1.kind = KEY_EVENT_RELEASE;
                ev1.windowId = windowId;
                ev1.modifiers = modifiers;
                ev1.clickCount = clicks;
                ev1.timestampNs = nowNs;
                ev1.holdDurationNs = held;
                fire1 = true;
            }
        }
    }
    SpinLock_unlock(&s_eventLock);

    if (fire1)
        fireDiscreteEventSubs(subs, subCount, &ev1);

    if (fire2)
        fireDiscreteEventSubs(subs, subCount, &ev2);
}

fn Key_pollEventHolds(u64 nowNs)
{
    if (atomic_load(&s_eventHeldCount) == 0u)
        return;

    u64 now = (nowNs > 0ULL) ? nowNs : NanoTime_now();
    u64 holdThreshold = atomic_load(&s_eventHoldThresholdNs);

    for (i32 k = 0; k < KEY_COUNT; k++) {
        if (atomic_load(&s_eventAnyCount) == 0u && !eventMaskHasBit(k))
            continue;

        KeyEventSub subs[KEY_EVENT_MAX_SUBS * 2u];
        u32 subCount = 0u;
        KeyEvent ev;
        memset(&ev, 0, sizeof(KeyEvent));
        bool fire = false;

        SpinLock_lock(&s_eventLock);
        KeyEventSlot *slot = &s_eventSlots[k];
        if (eventSlotDown(slot) && !eventSlotHoldFired(slot)) {
            u64 pTime = eventSlotPressTimeNs(slot);
            u64 held = (now >= pTime) ? (now - pTime) : 0ULL;
            if (held >= holdThreshold) {
                eventSlotSetHoldFired(slot, true);
                subCount = collectEventSubsLocked(k, subs, KEY_EVENT_MAX_SUBS * 2u);
                if (subCount > 0u) {
                    ev.keyCode = k;
                    ev.kind = KEY_EVENT_HOLD;
                    ev.windowId = eventSlotWindowId(slot);
                    ev.modifiers = eventSlotModifiers(slot);
                    ev.clickCount = eventSlotClickCount(slot);
                    ev.timestampNs = now;
                    ev.holdDurationNs = held;
                    fire = true;
                }
            }
        }
        SpinLock_unlock(&s_eventLock);

        if (fire)
            fireDiscreteEventSubs(subs, subCount, &ev);
    }
}
