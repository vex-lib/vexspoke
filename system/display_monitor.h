#ifndef SYSTEM_DISPLAY_MONITOR_H
#define SYSTEM_DISPLAY_MONITOR_H

#include "vex.h"

/**
 * system/display_monitor.h, single display monitor representation (Legacy: system/DisplayMonitor.java)
 *
 * Represents a physical or virtual display with both its logical point resolution (AppKit/UI coordinates)
 * and its physical pixel framebuffer resolution (backing swapchain / panel hardware pixels).
 */

;;CLASSNAME("DisplayMonitor")
CLASS(DisplayMonitor);

static inline DisplayMonitor DisplayMonitor_zero()
{
    DisplayMonitor out;
    out.id = 0;
    out.pointer = nullptr;
    return out;
}

DisplayMonitor DisplayMonitor_0();
#define DisplayMonitor_free(obj) Object_free(obj)

u32        DisplayMonitor_getId(DisplayMonitor m);
fn            DisplayMonitor_setId(DisplayMonitor m, u32 id);

string DisplayMonitor_getName(DisplayMonitor m);
fn            DisplayMonitor_setName(DisplayMonitor m, string name);

/** Active Physical Pixel Resolution (actual framebuffer pixels) */
i32         DisplayMonitor_getCurrentWidth(DisplayMonitor m);
fn            DisplayMonitor_setCurrentWidth(DisplayMonitor m, i32 val);

i32         DisplayMonitor_getCurrentHeight(DisplayMonitor m);
fn            DisplayMonitor_setCurrentHeight(DisplayMonitor m, i32 val);

/** Logical Point Resolution (AppKit / UI layout coordinates) */
i32         DisplayMonitor_getPointWidth(DisplayMonitor m);
fn            DisplayMonitor_setPointWidth(DisplayMonitor m, i32 val);

i32         DisplayMonitor_getPointHeight(DisplayMonitor m);
fn            DisplayMonitor_setPointHeight(DisplayMonitor m, i32 val);

/** Native Physical Panel Resolution (hardware panel pixel grid) */
i32         DisplayMonitor_getNativeWidth(DisplayMonitor m);
fn            DisplayMonitor_setNativeWidth(DisplayMonitor m, i32 val);

i32         DisplayMonitor_getNativeHeight(DisplayMonitor m);
fn            DisplayMonitor_setNativeHeight(DisplayMonitor m, i32 val);

i32         DisplayMonitor_getRefreshRate(DisplayMonitor m);
fn            DisplayMonitor_setRefreshRate(DisplayMonitor m, i32 val);

bool            DisplayMonitor_getHdrSupported(DisplayMonitor m);
fn            DisplayMonitor_setHdrSupported(DisplayMonitor m, bool val);

f32           DisplayMonitor_getDpi(DisplayMonitor m);
fn            DisplayMonitor_setDpi(DisplayMonitor m, f32 val);


#define DisplayMonitor(...) CONSTRUCTOR_DISPATCH(DisplayMonitor, __VA_ARGS__)
#endif
