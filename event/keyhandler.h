#ifndef EVENT_KEY_H
#define EVENT_KEY_H

#include "vex.h"

/**
 * event/keyhandler.h, high-level listener contract for hardware key events
 * (Legacy: event/KeyEvent.java).
 *
 * A KeyHandler is C's version of a Java interface: a vtable of callbacks plus
 * a leading `self` pointer. Any struct "implements" it by exposing one of
 * these with .self pointing at itself; every callback receives that pointer
 * back as its first argument (the `this` Java implied). Callbacks mirror the
 * Java methods; Java's `default fn` no-ops become nullptr pointers, every
 * dispatcher checks before invoking, so a listener only needs the callbacks
 * it cares about.
 *
 * Executed safely on the game thread via the lock-free input queue,
 * guaranteeing zero Thread-0 blocking from event handling.
 *
 * keyEvent packs the code + modifier flags (see input/key.h); exactNanos is
 * the reconstructed engine-epoch timestamp of the OS delivery.
 */

/**
 * any self                             - the implementing object, handed back to every callback
 * fn (*onCharTyped)(any self, u32 character) - default no-op in legacy
 */
typedef struct KeyHandler {
    any self;
    fn (*onKeyDown)(any self, i32 keyEvent, u64 exactNanos);
    fn (*onKeyUp)(any self, i32 keyEvent, u64 exactNanos);
    fn (*onKeyRepeat)(any self, i32 keyEvent, u64 exactNanos);
    fn (*onCharTyped)(any self, u32 character);
} KeyHandler;

#endif
