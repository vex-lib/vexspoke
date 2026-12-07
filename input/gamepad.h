#ifndef INPUT_GAMEPAD_H
#define INPUT_GAMEPAD_H

#include "vex.h"

/**
 * input/gamepad.h, Game Controller & Joystick Hardware Model.
 *
 * Models dual analog thumbsticks with circular deadzone filtering,
 * analog triggers, standard digital buttons, and dual-motor haptics.
 */

#define GAMEPAD_DEFAULT_DEADZONE 0.15f

/**
 * Digital button bitmask
 *
 * GAMEPAD_BUTTON_A      - Cross / Action 1
 * GAMEPAD_BUTTON_B      - Circle / Action 2
 * GAMEPAD_BUTTON_X      - Square / Action 3
 * GAMEPAD_BUTTON_Y      - Triangle / Action 4
 * GAMEPAD_BUTTON_L1     - Left Bumper
 * GAMEPAD_BUTTON_R1     - Right Bumper
 * GAMEPAD_BUTTON_L3     - Left Thumbstick Click
 * GAMEPAD_BUTTON_R3     - Right Thumbstick Click
 * GAMEPAD_BUTTON_START  - Options / Menu
 * GAMEPAD_BUTTON_SELECT - Share / Back
 * GAMEPAD_BUTTON_HOME   - System / Guide
 */
enum {
    GAMEPAD_BUTTON_A            = (1u << 0),
    GAMEPAD_BUTTON_B            = (1u << 1),
    GAMEPAD_BUTTON_X            = (1u << 2),
    GAMEPAD_BUTTON_Y            = (1u << 3),
    GAMEPAD_BUTTON_L1           = (1u << 4),
    GAMEPAD_BUTTON_R1           = (1u << 5),
    GAMEPAD_BUTTON_L3           = (1u << 6),
    GAMEPAD_BUTTON_R3           = (1u << 7),
    GAMEPAD_BUTTON_DPAD_UP      = (1u << 8),
    GAMEPAD_BUTTON_DPAD_DOWN    = (1u << 9),
    GAMEPAD_BUTTON_DPAD_LEFT    = (1u << 10),
    GAMEPAD_BUTTON_DPAD_RIGHT   = (1u << 11),
    GAMEPAD_BUTTON_START        = (1u << 12),
    GAMEPAD_BUTTON_SELECT       = (1u << 13),
    GAMEPAD_BUTTON_HOME         = (1u << 14)
};

/**
 * u32 buttons        - Bitmask of active pressed buttons
 * vec2f leftStick    - Filtered deadzone vector [-1.0, +1.0]
 * vec2f rightStick   - Filtered deadzone vector [-1.0, +1.0]
 * f32 leftTrigger    - Normalized trigger squeeze [0.0, 1.0]
 * f32 rightTrigger   - Normalized trigger squeeze [0.0, 1.0]
 * f32 rumbleLowFreq  - Low frequency heavy rumble [0.0, 1.0]
 * f32 rumbleHighFreq - High frequency sharp rumble [0.0, 1.0]
 */
typedef struct GamepadState {
    u32 buttons;
    vec2f      leftStick;
    vec2f      rightStick;
    f32    leftTrigger;
    f32    rightTrigger;
    f32    rumbleLowFreq;
    f32    rumbleHighFreq;
    bool     isConnected;
} GamepadState;

GamepadState GamepadState_0();
#define GamepadState(...) CONSTRUCTOR_DISPATCH(GamepadState, __VA_ARGS__)
bool GamepadState_isDown(readonly GamepadState *state, u32 buttonMask);
static inline fn GamepadState_setButtons(GamepadState *state, u32 buttons) {
    if (state)
        (*state).buttons = buttons;
}

/** Circular deadzone math; returns the filtered vector by value. */
vec2f Gamepad_applyCircularDeadzone(vec2f rawStick, f32 deadzone);

#endif
