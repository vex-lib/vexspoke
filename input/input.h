#ifndef INPUT_INPUT_H
#define INPUT_INPUT_H

/**
 * input/input.h, THE input directory header.
 * One include for the input subsystem: focus, gamepad, gesture,
 * hardware_event, key, key_map, mouse, piano_key, touch, turntable.
 * Sub-headers stay includable individually; this header is the door engine
 * code uses.
 */

#include "vex.h"
#include "input/gamepad.h"
#include "input/gesture.h"
#include "input/piano_key.h"
#include "input/turntable.h"
#include "input/hardware_event.h"
#include "input/focus.h"
#include "input/key.h"
#include "input/key_map.h"
#include "input/mouse.h"
#include "input/touch.h"

#endif /** INPUT_INPUT_H */
