#ifndef INPUT_GESTURE_H
#define INPUT_GESTURE_H

#include "vex.h"

/**
 * input/gesture.h, Multi-Touch Trackpad & Gesture Hardware Model.
 *
 * Models trackpad pinch magnification, two-finger rotation, momentum scroll
 * inertia, and multi-finger directional swipes.
 */

typedef enum GesturePhase {
    GESTURE_PHASE_NONE = 0,
    GESTURE_PHASE_BEGAN,
    GESTURE_PHASE_CHANGED,
    GESTURE_PHASE_ENDED,
    GESTURE_PHASE_CANCELLED,
    GESTURE_PHASE_MOMENTUM
} GesturePhase;

typedef enum SwipeDirection {
    SWIPE_NONE = 0,
    SWIPE_LEFT,
    SWIPE_RIGHT,
    SWIPE_UP,
    SWIPE_DOWN
} SwipeDirection;

/**
 * vec2f focalPoint       - Normalized or pixel coordinate of gesture origin
 * f32 magnificationDelta - Pinch scale delta (+ zoom in, - zoom out)
 * f32 rotationDeltaRad   - Two-finger rotation angle in radians (+ CW, - CCW)
 * vec2f scrollDelta      - Smooth scroll delta (horizontal & vertical)
 * SwipeDirection swipe   - Discrete multi-finger swipe if detected
 */
typedef struct GestureEvent {
    GesturePhase   phase;
    vec2f            focalPoint;
    f32          magnificationDelta;
    f32          rotationDeltaRad;
    vec2f            scrollDelta;
    SwipeDirection swipe;
    u64       timestampUs;
} GestureEvent;

static inline GestureEvent GestureEvent_2(GesturePhase phase, f32 magnificationDelta) {
    return (GestureEvent) { .phase = phase, .magnificationDelta = magnificationDelta };
}
#define GestureEvent(...) CONSTRUCTOR_DISPATCH(GestureEvent, __VA_ARGS__)
static inline fn GestureEvent_setPhase(GestureEvent *event, GesturePhase phase) {
    if (event)
        (*event).phase = phase;
}
static inline fn GestureEvent_setMagnificationDelta(GestureEvent *event, f32 delta) {
    if (event)
        (*event).magnificationDelta = delta;
}

/**
 * f32 currentScale       - Absolute accumulated zoom scale (default 1.0)
 * f32 currentRotationRad - Absolute accumulated rotation
 * vec2f scrollVelocity   - Inertia velocity decay
 */
typedef struct GestureState {
    f32  currentScale;
    f32  currentRotationRad;
    vec2f    focalPoint;
    vec2f    scrollVelocity;
    bool   isPinching;
    bool   isRotating;
} GestureState;

GestureState GestureState_0();
#define GestureState(...) CONSTRUCTOR_DISPATCH(GestureState, __VA_ARGS__)
fn GestureState_processEvent(GestureState *state, GestureEvent event);
fn GestureState_tick(GestureState *state, f32 deltaSeconds);

#endif
