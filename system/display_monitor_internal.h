#ifndef SYSTEM_DISPLAY_MONITOR_INTERNAL_H
#define SYSTEM_DISPLAY_MONITOR_INTERNAL_H

#include "vex.h"
#include "system/display_monitor.h"

/**
 * Private state for DisplayMonitor.
 *
 * u32 id            - monitor identifier
 * utf8 name[128]    - display name string
 * i32 currentWidth  - active physical pixels
 * i32 currentHeight - active physical pixels
 * i32 pointWidth    - logical points
 * i32 pointHeight   - logical points
 * i32 nativeWidth   - hardware panel native pixels
 * i32 nativeHeight  - hardware panel native pixels
 * i32 refreshRate   - Hz
 * bool hdrSupported - HDR capability flag
 * f32 dpi           - scale factor / density
 */
struct DisplayMonitorData {
    u32 id;
    utf8 name[128];
    i32 currentWidth;
    i32 currentHeight;
    i32 pointWidth;
    i32 pointHeight;
    i32 nativeWidth;
    i32 nativeHeight;
    i32 refreshRate;
    bool hdrSupported;
    f32 dpi;
};

#endif
