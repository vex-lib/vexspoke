#ifndef VEX_VEXSPOKE_TEST_H
#define VEX_VEXSPOKE_TEST_H

#include "vex.h"

/**
 * Single suite entry in the consolidated vex/vexspoke automated test runner.
 * name: CLI filter token matching argv[1].
 * run: suite entrypoint returning 0 on pass or non-zero on failure.
 */
typedef struct SuiteEntry {
    string name;
    i32 (*run)();
} SuiteEntry;

/**
 * Probe accumulator for discrete KeyEvent suite checks.
 *
 * u32 presses      - count of KEY_EVENT_PRESS
 * u32 doubles      - count of KEY_EVENT_DOUBLE_CLICK
 * u32 triples      - count of KEY_EVENT_TRIPLE_CLICK
 * u32 holds        - count of KEY_EVENT_HOLD
 * u32 releases     - count of KEY_EVENT_RELEASE
 * u64 lastHoldNs   - holdDurationNs of most recent HOLD or RELEASE
 */
typedef struct KeyEventProbe {
    u32 presses;
    u32 doubles;
    u32 triples;
    u32 holds;
    u32 releases;
    u64 lastHoldNs;
} KeyEventProbe;

/**
 * Probe accumulator for KeyLiveEvent suite checks.
 *
 * u32 downEvents       - count of physical press callbacks
 * u32 upEvents         - count of physical release callbacks
 * u32 lastPressCount   - pressCount of last callback
 * u64 lastHoldNs       - holdDurationNs of last release callback
 * u64 lastLatencyNs    - queueLatencyNs of last callback
 * bool lastRawHid      - fromRawHid flag of last callback
 * u8 _pad[7]           - alignment padding
 */
typedef struct KeyLiveProbe {
    u32 downEvents;
    u32 upEvents;
    u32 lastPressCount;
    u64 lastHoldNs;
    u64 lastLatencyNs;
    bool lastRawHid;
    u8 _pad[7];
} KeyLiveProbe;

#endif
