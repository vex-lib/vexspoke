/**
 * key_map_test/test.c, headless verification of the KeyMap input binding
 * registry. Covers lifecycle, bind/match/unbind, growth, empty/null safety,
 * combo building from live modifier state, and per-frame resolution.
 */

#include "vex.h"
#include <stdio.h>
#include <unistd.h>

#include "input/key_map.h"
#include "input/key.h"
#include "input/mouse.h"
#include "nio/mem.h"

static i32 g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond);          \
            g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** ── Test callbacks ──────────────────────────────────────── */
static i32 g_fires = 0;
static i64 g_firedCombo = 0;

/** Records the most recent combo delivered by a KeyMap binding. */
static fn onFire(any userdata, i64 combo) {
    (discard) userdata;
    g_fires++;
    g_firedCombo = combo;
}

/** Adds a distinct callback marker to verify replacement and dispatch routing. */
static fn onFire2(any userdata, i64 combo) {
    (discard) userdata;
    (discard) combo;
    g_fires += 10;
}

/** ── Tests ───────────────────────────────────────────────── */

/** Checks arena-backed map creation, empty state, and destruction. */
static fn test_create_destroy() {
    MemoryArena *arena = MemoryArena(64u << 20);
    CHECK(arena != nullptr);

    KeyMap *map = KeyMap(arena);
    CHECK(map != nullptr);
    CHECK(KeyMap_isEmpty(map));
    CHECK(KeyMap_count(map) == 0);

    KeyMap_destroy(map);
    CHECK(KeyMap_count(map) == 0);
    CHECK(KeyMap_isEmpty(map));

    MemoryArena_destroy(arena);
}

/** Checks safe results for null map arguments across the public operations. */
static fn test_null_safety() {
    CHECK(KeyMap(nullptr) == nullptr);
    CHECK(KeyMap_count(nullptr) == 0);
    CHECK(KeyMap_isEmpty(nullptr) == true);
    CHECK(KeyMap_match(nullptr, 0) == nullptr);
    CHECK(KeyMap_bind(nullptr, 0, onFire, nullptr) == false);
    CHECK(KeyMap_unbind(nullptr, 0, onFire) == false);
    CHECK(KeyMap_isMultiTapEnabled(nullptr) == false);
    CHECK(KeyMap_getLongPressNanos(nullptr) == 0);
}

;;GETTER
static inline i64 KeyBinding_combo(const KeyBinding *s)
{
    return (*s).combo;
}
;;GETTER
static inline KeyBindingFn KeyBinding_fn(const KeyBinding *s)
{
    return (*s).fn;
}
;;GETTER
static inline any KeyBinding_userdata(const KeyBinding *s)
{
    return (*s).userdata;
}

/** Checks exact combo binding, lookup hits, misses, and count updates. */
static fn test_bind_and_match() {
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 cmdA = KMOD_CMD | KEY_A;
    CHECK(KeyMap_bind(map, cmdA, onFire, nullptr));
    CHECK(KeyMap_count(map) == 1);
    CHECK(!KeyMap_isEmpty(map));

    const KeyBinding *hit = KeyMap_match(map, cmdA);
    CHECK(hit != nullptr);
    CHECK(KeyBinding_combo(hit) == cmdA);
    CHECK(KeyBinding_fn(hit) == onFire);

    CHECK(KeyMap_match(map, KEY_A) == nullptr);
    CHECK(KeyMap_match(map, KMOD_CMD | KEY_B) == nullptr);

    i64 f64Left = KMODE_f64_TAP | MOUSE_LEFT;
    CHECK(KeyMap_bind(map, f64Left, onFire2, nullptr));
    CHECK(KeyMap_count(map) == 2);

    hit = KeyMap_match(map, cmdA);
    CHECK(hit != nullptr);
    CHECK(KeyBinding_fn(hit) == onFire);

    hit = KeyMap_match(map, f64Left);
    CHECK(hit != nullptr);
    CHECK(KeyBinding_fn(hit) == onFire2);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
}

/** Checks rebinding a combo updates its userdata without duplicating the entry. */
static fn test_bind_replaces() {
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 combo = KMOD_CMD | KEY_S;
    CHECK(KeyMap_bind(map, combo, onFire, nullptr));
    CHECK(KeyMap_count(map) == 1);

    CHECK(KeyMap_bind(map, combo, onFire, (any) 0x1234));
    CHECK(KeyMap_count(map) == 1);

    const KeyBinding *hit = KeyMap_match(map, combo);
    CHECK(hit != nullptr);
    CHECK(KeyBinding_userdata(hit) == (any) 0x1234);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
}

/** Checks removal of selected bindings and preservation of unrelated entries. */
static fn test_unbind() {
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 cmdA = KMOD_CMD | KEY_A;
    i64 cmdB = KMOD_CMD | KEY_B;
    CHECK(KeyMap_bind(map, cmdA, onFire, nullptr));
    CHECK(KeyMap_bind(map, cmdB, onFire2, nullptr));
    CHECK(KeyMap_count(map) == 2);

    CHECK(KeyMap_unbind(map, cmdA, onFire));
    CHECK(KeyMap_count(map) == 1);
    CHECK(KeyMap_match(map, cmdA) == nullptr);
    CHECK(KeyMap_match(map, cmdB) != nullptr);

    CHECK(KeyMap_unbind(map, cmdB, onFire2));
    CHECK(KeyMap_count(map) == 0);
    CHECK(KeyMap_isEmpty(map));

    CHECK(!KeyMap_unbind(map, cmdA, onFire));

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
}

/** Checks the binding table grows beyond its initial capacity and remains searchable. */
static fn test_growth() {
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    for (i32 i = 0; i < 24; i++) {
        i64 combo = (i64)(KEY_A + i);
        CHECK(KeyMap_bind(map, combo, onFire, nullptr));
    }
    CHECK(KeyMap_count(map) == 24);

    for (i32 i = 0; i < 24; i++) {
        i64 combo = (i64)(KEY_A + i);
        const KeyBinding *hit = KeyMap_match(map, combo);
        CHECK(hit != nullptr);
        CHECK(KeyBinding_combo(hit) == combo);
    }

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
}

/** Checks encoded modifier, gesture, key, and mask bit positions. */
static fn test_combo_constants() {
    i64 cmdA = KMOD_CMD | KEY_A;
    CHECK(cmdA == ((1LL << 36) | 0x41));

    i64 dblLeft = KMODE_f64_TAP | MOUSE_LEFT;
    CHECK(dblLeft == (1LL << 52));

    i64 cmdShiftF4 = KMOD_CMD | KMOD_SHIFT | KEY_F4;
    CHECK(cmdShiftF4 == ((1LL << 36) | (1LL << 32) | 293));

    CHECK(KEY_CODE_MASK == 0x00000000FFFFFFFFLL);
    CHECK(KMODE_MASK    == 0x00F0000000000000LL);
}

/** Checks combo construction from current key modifier state. */
static fn test_build_combo() {
    Key_init();

    i64 combo = KeyMap_buildCombo(KEY_A, KMODE_TAP);
    CHECK(combo == KEY_A);

    Key_pushEvent(0, KEY_LEFT_SUPER, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();
    CHECK(Key_isDown(KEY_LEFT_SUPER));

    combo = KeyMap_buildCombo(KEY_A, KMODE_TAP);
    CHECK((combo & KMOD_CMD) != 0);
    CHECK((combo & KEY_CODE_MASK) == KEY_A);

    Key_pushEvent(0, KEY_LEFT_SHIFT, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();

    combo = KeyMap_buildCombo(KEY_A, KMODE_TAP);
    CHECK((combo & KMOD_CMD) != 0);
    CHECK((combo & KMOD_SHIFT) != 0);

    Key_pushEvent(0, KEY_LEFT_SUPER, KEY_ACTION_UP, 0);
    Key_pushEvent(0, KEY_LEFT_SHIFT, KEY_ACTION_UP, 0);
    Key_dispatchEvents();

    combo = KeyMap_buildCombo(KEY_A, KMODE_TAP);
    CHECK(combo == KEY_A);

    Key_shutdown();
}

/** Checks hold-duration threshold mapping into the gesture bits. */
static fn test_build_combo_with_hold() {
    Key_init();

    Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();

    i64 combo = KeyMap_buildComboForHold(KEY_A, 0);
    CHECK((combo & KMODE_MASK) == KMODE_TAP);

    combo = KeyMap_buildComboForHold(KEY_A, 1ULL);
    CHECK((combo & KMODE_MASK) == KMODE_LONG_PRESS);

    CHECK((combo & KEY_CODE_MASK) == KEY_A);

    Key_pushEvent(0, KEY_A, KEY_ACTION_UP, 0);
    Key_dispatchEvents();
    Key_shutdown();
}

/** ── Resolution (KeyMap_resolve) ──────────────────────────── */

static i32 g_fireCount = 0;
static i64 g_fireCombo = -1;

/** Records callback count and resolved combo for gesture-resolution cases. */
static fn onResolveFire(any userdata, i64 combo) {
    g_fireCount++;
    g_fireCombo = combo;
    (discard) userdata;
}

/**
 * Short tap window + settle sleep: settlement is an OWNERSHIP of the pending
 * window, so tests drive it with a 30ms window and wait 40ms, same settle
 * semantics as the 250ms platform drivers, without 250ms of test latency.
 */
#define TAP_WIN_NS 30000000ULL /** 30 ms tap window */
#define SETTLE_SLEEP_US 40000 /** 40 ms > window, so settlement always lands */


/** Sends one synthetic key press/release using the requested tap window. */
static fn tapKeyWin(i32 key, u64 winNanos) {
    Key_pushEvent(0, key, KEY_ACTION_DOWN, winNanos);
    Key_dispatchEvents();
    Key_pushEvent(0, key, KEY_ACTION_UP, winNanos);
    Key_dispatchEvents();
}

/** Waits beyond the configured i16 tap window so pending taps settle. */
static fn settle() {
    usleep(SETTLE_SLEEP_US);
}

/** Presses or releases the synthetic Super modifier and dispatches it. */
static fn holdSuper(bool down) {
    Key_pushEvent(0, KEY_LEFT_SUPER, down ? KEY_ACTION_DOWN : KEY_ACTION_UP, 250000000ULL);
    Key_dispatchEvents();
}

/** Checks one pending tap settles, fires its binding once, and is consumed. */
static fn test_resolve_tap() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 cmdA = KMOD_CMD | KEY_A;
    CHECK(KeyMap_bind(map, cmdA, onResolveFire, nullptr));

    g_fireCount = 0;
    holdSuper(true);
    tapKeyWin(KEY_A, TAP_WIN_NS);

    i64 combo = -1;
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_PENDING);
    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 0);

    settle();
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK(g_fireCombo == cmdA);
    CHECK(combo == cmdA);

    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);

    holdSuper(false);
    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Checks a settled d64 tap selects the more specific d64-tap binding. */
static fn test_resolve_specificity() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    CHECK(KeyMap_bind(map, KEY_A | KMODE_TAP, onResolveFire, nullptr));
    CHECK(KeyMap_bind(map, KEY_A | KMODE_f64_TAP, onResolveFire, nullptr));

    g_fireCount = 0;
    tapKeyWin(KEY_A, TAP_WIN_NS);
    tapKeyWin(KEY_A, TAP_WIN_NS);

    i64 combo = -1;
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_PENDING);
    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 0);

    settle();
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK((combo & KMODE_MASK) == KMODE_f64_TAP);

    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Checks modifier matching is exact for plain and Cmd-modified bindings. */
static fn test_resolve_modifier_exact() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 plainA = KEY_A | KMODE_TAP;
    i64 cmdA = KMOD_CMD | KEY_A | KMODE_TAP;
    CHECK(KeyMap_bind(map, plainA, onResolveFire, nullptr));
    CHECK(KeyMap_bind(map, cmdA, onResolveFire, nullptr));

    g_fireCount = 0;
    holdSuper(true);
    tapKeyWin(KEY_A, TAP_WIN_NS);
    i64 combo = -1;
    settle();
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK(g_fireCombo == cmdA);

    holdSuper(false);
    g_fireCount = 0;
    tapKeyWin(KEY_A, TAP_WIN_NS);
    settle();
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK(g_fireCombo == plainA);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Checks a settled right-button d64 click resolves and consumes its binding. */
static fn test_resolve_mouse() {
    Mouse_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 dblRight = MOUSE_RIGHT | KMODE_f64_TAP;
    CHECK(KeyMap_bind(map, dblRight, onResolveFire, nullptr));

    Mouse_pushButtonEvent(0, MOUSE_RIGHT, KEY_ACTION_DOWN, TAP_WIN_NS);
    Mouse_dispatchEvents();
    Mouse_pushButtonEvent(0, MOUSE_RIGHT, KEY_ACTION_UP, TAP_WIN_NS);
    Mouse_dispatchEvents();
    Mouse_pushButtonEvent(0, MOUSE_RIGHT, KEY_ACTION_DOWN, TAP_WIN_NS);
    Mouse_dispatchEvents();
    Mouse_pushButtonEvent(0, MOUSE_RIGHT, KEY_ACTION_UP, TAP_WIN_NS);
    Mouse_dispatchEvents();

    g_fireCount = 0;
    i64 combo = -1;
    CHECK(Mouse_tapPhase(MOUSE_RIGHT) == MOUSE_TAP_PENDING);
    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 0);

    settle();
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK(g_fireCombo == dblRight);

    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Mouse_shutdown();
}

/** Checks a i64 press fires after its threshold and remains latched until release. */
static fn test_resolve_long_press() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 holdA = KEY_A | KMODE_LONG_PRESS;
    CHECK(KeyMap_bind(map, holdA, onResolveFire, nullptr));

    Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();

    g_fireCount = 0;
    i64 combo = -1;
    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 0);

    usleep(450 * 1000);
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK((combo & KMODE_MASK) == KMODE_LONG_PRESS);

    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK(Key_isLongPressFired(KEY_A));

    Key_pushEvent(0, KEY_A, KEY_ACTION_UP, 0);
    Key_dispatchEvents();
    CHECK(!Key_isLongPressFired(KEY_A));
    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Checks a i64-press hit consumes the press so release cannot also fire tap. */
static fn test_long_press_single_fire() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    CHECK(KeyMap_bind(map, KEY_A | KMODE_LONG_PRESS, onResolveFire, nullptr));
    CHECK(KeyMap_bind(map, KEY_A | KMODE_TAP, onResolveFire, nullptr));

    Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, TAP_WIN_NS);
    Key_dispatchEvents();

    g_fireCount = 0;
    i64 combo = -1;
    usleep(450 * 1000);
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK((combo & KMODE_MASK) == KMODE_LONG_PRESS);

    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);

    Key_pushEvent(0, KEY_A, KEY_ACTION_UP, 0);
    Key_dispatchEvents();
    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Checks disabled multi-tap mode resolves taps immediately and excludes f64s. */
static fn test_multi_tap_disabled() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    CHECK(KeyMap_isMultiTapEnabled(map));
    KeyMap_setMultiTapEnabled(map, false);
    CHECK(!KeyMap_isMultiTapEnabled(map));

    CHECK(KeyMap_bind(map, KEY_A | KMODE_TAP, onResolveFire, nullptr));
    CHECK(KeyMap_bind(map, KEY_A | KMODE_f64_TAP, onResolveFire, nullptr));

    g_fireCount = 0;
    tapKeyWin(KEY_A, TAP_WIN_NS);
    i64 combo = -1;
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK((combo & KMODE_MASK) == KMODE_TAP);

    tapKeyWin(KEY_A, TAP_WIN_NS);
    tapKeyWin(KEY_A, TAP_WIN_NS);
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 2);
    CHECK((combo & KMODE_MASK) == KMODE_TAP);
    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 2);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Checks per-key gesture phases through pending, settlement, and consumption. */
static fn test_tap_phase() {
    Key_init();

    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_NONE);
    CHECK(!Key_isLongPressFired(KEY_A));

    Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, TAP_WIN_NS);
    Key_dispatchEvents();
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_PENDING);
    Key_pushEvent(0, KEY_A, KEY_ACTION_UP, TAP_WIN_NS);
    Key_dispatchEvents();
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_PENDING);
    settle();
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_SINGLE);

    Key_resetTaps(KEY_A);
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_NONE);

    Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, TAP_WIN_NS);
    Key_dispatchEvents();
    Key_pushEvent(0, KEY_A, KEY_ACTION_UP, TAP_WIN_NS);
    Key_dispatchEvents();
    Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, TAP_WIN_NS);
    Key_dispatchEvents();
    Key_pushEvent(0, KEY_A, KEY_ACTION_UP, TAP_WIN_NS);
    Key_dispatchEvents();
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_PENDING);
    settle();
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_f64);
    Key_resetTaps(KEY_A);

    for (i32 i = 0; i < 3; i++) {
        Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, TAP_WIN_NS);
        Key_dispatchEvents();
        Key_pushEvent(0, KEY_A, KEY_ACTION_UP, TAP_WIN_NS);
        Key_dispatchEvents();
    }
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_PENDING);
    settle();
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_TRIPLE);
    Key_resetTaps(KEY_A);
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_NONE);

    Key_shutdown();
}

/** Checks a modifier change starts a fresh tap sequence rather than accumulating. */
static fn test_modifier_breaks_sequence() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 cmdQ = KMOD_CMD | KMODE_TAP | KEY_Q;
    CHECK(KeyMap_bind(map, cmdQ, onResolveFire, nullptr));

    g_fireCount = 0;
    tapKeyWin(KEY_Q, TAP_WIN_NS);
    holdSuper(true);
    tapKeyWin(KEY_Q, TAP_WIN_NS);

    i64 combo = -1;
    CHECK(!KeyMap_resolve(map, &combo));
    settle();
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK(g_fireCombo == cmdQ);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Runs KeyMap lifecycle, binding, combo construction, and gesture-resolution cases. */
i32 main() {
    test_create_destroy();
    test_null_safety();
    test_bind_and_match();
    test_bind_replaces();
    test_unbind();
    test_growth();
    test_combo_constants();
    test_build_combo();
    test_build_combo_with_hold();
    test_resolve_tap();
    test_resolve_specificity();
    test_resolve_modifier_exact();
    test_resolve_mouse();
    test_resolve_long_press();
    test_long_press_single_fire();
    test_multi_tap_disabled();
    test_tap_phase();
    test_modifier_breaks_sequence();

    if (g_failures == 0)
        printf("key_map_test: all checks passed\n");
    else
        printf("key_map_test: %d FAILURES\n", g_failures);
    return g_failures == 0 ? 0 : 1;
}
