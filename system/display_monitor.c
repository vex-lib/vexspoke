#include "vex.h"
#include "system/display_monitor_internal.h"

#include <stdlib.h>

#include "nio/mem.h"
#include "oop/vexspoke_type.h"
#include "nio/vexspoke_memory.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Display_monitor
 * ============================================================================
 * Single display monitor representation: id, name, current/native pixel
 * resolutions, logical point size, refresh rate, HDR flag, and DPI scale,
 * the fields the system probe fills and the window/compositor layers read.
 * The struct is arena-allocated zeroed with dpi defaulting to 1.0, and every
 * field has a symmetric getter/setter pair per the Symmetric Getter/Setter
 * Completeness Law; getters return safe defaults on null.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: Display_monitor (system/display_monitor.c)
 * ============================================================================
 * single display monitor representation (Legacy: system/DisplayMonitor.java)
 *
 * STRUCT FIELDS (local to this file):
 * ----------------------------------------------------------------------------
 *   DisplayMonitor {
 *     u32 id;               // monitor identifier
 *     utf8 name[128];            // display name string
 *     i32 currentWidth;      // active physical pixel width
 *     i32 currentHeight;     // active physical pixel height
 *     i32 pointWidth;        // logical point width (UI space)
 *     i32 pointHeight;       // logical point height (UI space)
 *     i32 nativeWidth;       // hardware panel native width
 *     i32 nativeHeight;      // hardware panel native height
 *     i32 refreshRate;       // refresh rate in Hz
 *     bool hdrSupported;         // HDR capability flag
 *     f32 dpi;                 // density / scale factor
 *   }
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Constructors:
 *   - DisplayMonitor_0()
 *
 * Core Functions:
 *   - DisplayMonitor_free(monitor)
 *
 * Setters:
 *   - DisplayMonitor_setId(m, id)
 *   - DisplayMonitor_setName(m, name)
 *   - DisplayMonitor_setCurrentWidth(m, val)
 *   - DisplayMonitor_setCurrentHeight(m, val)
 *   - DisplayMonitor_setPointWidth(m, val)
 *   - DisplayMonitor_setPointHeight(m, val)
 *   - DisplayMonitor_setNativeWidth(m, val)
 *   - DisplayMonitor_setNativeHeight(m, val)
 *   - DisplayMonitor_setRefreshRate(m, val)
 *   - DisplayMonitor_setHdrSupported(m, val)
 *   - DisplayMonitor_setDpi(m, val)
 *
 * Getters:
 *   - DisplayMonitor_getId(m)
 *   - DisplayMonitor_getName(m)
 *   - DisplayMonitor_getCurrentWidth(m)
 *   - DisplayMonitor_getCurrentHeight(m)
 *   - DisplayMonitor_getPointWidth(m)
 *   - DisplayMonitor_getPointHeight(m)
 *   - DisplayMonitor_getNativeWidth(m)
 *   - DisplayMonitor_getNativeHeight(m)
 *   - DisplayMonitor_getRefreshRate(m)
 *   - DisplayMonitor_getHdrSupported(m)
 *   - DisplayMonitor_getDpi(m)
 * ============================================================================
 */


/**
 * i32 currentWidth - active physical pixels
 * i32 pointWidth   - logical points
 * i32 nativeWidth  - hardware panel native pixels
 * i32 refreshRate  - Hz
 * f32 dpi          - scale factor / density
 */
;;GETTER
static inline i32 DisplayMonitor_currentHeight(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).currentHeight;
}
;;GETTER
static inline i32 *DisplayMonitor_currentHeightMut(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).currentHeight;
}
;;GETTER
static inline i32 DisplayMonitor_currentWidth(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).currentWidth;
}
;;GETTER
static inline i32 *DisplayMonitor_currentWidthMut(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).currentWidth;
}
;;GETTER
static inline f32 DisplayMonitor_dpi(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return 1.0f;

    return (*x).dpi;
}
;;GETTER
static inline f32 *DisplayMonitor_dpiMut(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).dpi;
}
;;GETTER
static inline bool DisplayMonitor_hdrSupported(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return false;

    return (*x).hdrSupported;
}
;;GETTER
static inline bool *DisplayMonitor_hdrSupportedMut(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).hdrSupported;
}
;;GETTER
static inline u32 DisplayMonitor_id(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).id;
}
;;GETTER
static inline u32 *DisplayMonitor_idMut(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).id;
}
;;GETTER
static inline utf8 *DisplayMonitor_nameMut(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return (*x).name;
}
;;GETTER
static inline string DisplayMonitor_name(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return "";

    return (*x).name;
}
;;GETTER
static inline i32 DisplayMonitor_nativeHeight(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).nativeHeight;
}
;;GETTER
static inline i32 *DisplayMonitor_nativeHeightMut(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).nativeHeight;
}
;;GETTER
static inline i32 DisplayMonitor_nativeWidth(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).nativeWidth;
}
;;GETTER
static inline i32 *DisplayMonitor_nativeWidthMut(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).nativeWidth;
}
;;GETTER
static inline i32 DisplayMonitor_pointHeight(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).pointHeight;
}
;;GETTER
static inline i32 *DisplayMonitor_pointHeightMut(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).pointHeight;
}
;;GETTER
static inline i32 DisplayMonitor_pointWidth(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).pointWidth;
}
;;GETTER
static inline i32 *DisplayMonitor_pointWidthMut(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).pointWidth;
}
;;GETTER
static inline i32 DisplayMonitor_refreshRate(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).refreshRate;
}
;;GETTER
static inline i32 *DisplayMonitor_refreshRateMut(DisplayMonitor s)
{
    DisplayMonitorData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).refreshRate;
}


DisplayMonitor DisplayMonitor_0() {
    DisplayMonitorData *dataPtr = (DisplayMonitorData*) Memory_alloc(TYPE_DISPLAY_MONITOR_SINGLETON, Vexspoke_arena(), sizeof(DisplayMonitorData));
    if (!dataPtr)
        return DisplayMonitor_zero();
    memset(dataPtr, 0, sizeof(DisplayMonitorData));
    DisplayMonitor m;
    m.id = TYPE_DISPLAY_MONITOR_SINGLETON;
    m.pointer = dataPtr;
    DisplayMonitor_setDpi(m, 1.0f);
    return m;
}

u32 DisplayMonitor_getId(DisplayMonitor m) {
    return (m.pointer && m.pointer != FREED) ? DisplayMonitor_id(m) : 0;
}

fn DisplayMonitor_setId(DisplayMonitor m, u32 id) {
    if (m.pointer && m.pointer != FREED)
        (*DisplayMonitor_idMut(m)) = id;
}

string DisplayMonitor_getName(DisplayMonitor m) {
    return (m.pointer && m.pointer != FREED) ? DisplayMonitor_name(m) : "";
}

fn DisplayMonitor_setName(DisplayMonitor m, string name) {
    if (!m.pointer || m.pointer == FREED)
        return;
    if (name) {
        strncpy(DisplayMonitor_nameMut(m), name, sizeof ((DisplayMonitorData){0}).name - 1);
        DisplayMonitor_nameMut(m)[sizeof ((DisplayMonitorData){0}).name - 1] = '\0';
    } else {
        DisplayMonitor_nameMut(m)[0] = '\0';
    }
}

i32 DisplayMonitor_getCurrentWidth(DisplayMonitor m) {
    return (m.pointer && m.pointer != FREED) ? DisplayMonitor_currentWidth(m) : 0;
}

fn DisplayMonitor_setCurrentWidth(DisplayMonitor m, i32 val) {
    if (m.pointer && m.pointer != FREED)
        (*DisplayMonitor_currentWidthMut(m)) = val;
}

i32 DisplayMonitor_getCurrentHeight(DisplayMonitor m) {
    return (m.pointer && m.pointer != FREED) ? DisplayMonitor_currentHeight(m) : 0;
}

fn DisplayMonitor_setCurrentHeight(DisplayMonitor m, i32 val) {
    if (m.pointer && m.pointer != FREED)
        (*DisplayMonitor_currentHeightMut(m)) = val;
}

i32 DisplayMonitor_getPointWidth(DisplayMonitor m) {
    return (m.pointer && m.pointer != FREED) ? DisplayMonitor_pointWidth(m) : 0;
}

fn DisplayMonitor_setPointWidth(DisplayMonitor m, i32 val) {
    if (m.pointer && m.pointer != FREED)
        (*DisplayMonitor_pointWidthMut(m)) = val;
}

i32 DisplayMonitor_getPointHeight(DisplayMonitor m) {
    return (m.pointer && m.pointer != FREED) ? DisplayMonitor_pointHeight(m) : 0;
}

fn DisplayMonitor_setPointHeight(DisplayMonitor m, i32 val) {
    if (m.pointer && m.pointer != FREED)
        (*DisplayMonitor_pointHeightMut(m)) = val;
}

i32 DisplayMonitor_getNativeWidth(DisplayMonitor m) {
    return (m.pointer && m.pointer != FREED) ? DisplayMonitor_nativeWidth(m) : 0;
}

fn DisplayMonitor_setNativeWidth(DisplayMonitor m, i32 val) {
    if (m.pointer && m.pointer != FREED)
        (*DisplayMonitor_nativeWidthMut(m)) = val;
}

i32 DisplayMonitor_getNativeHeight(DisplayMonitor m) {
    return (m.pointer && m.pointer != FREED) ? DisplayMonitor_nativeHeight(m) : 0;
}

fn DisplayMonitor_setNativeHeight(DisplayMonitor m, i32 val) {
    if (m.pointer && m.pointer != FREED)
        (*DisplayMonitor_nativeHeightMut(m)) = val;
}

i32 DisplayMonitor_getRefreshRate(DisplayMonitor m) {
    return (m.pointer && m.pointer != FREED) ? DisplayMonitor_refreshRate(m) : 0;
}

fn DisplayMonitor_setRefreshRate(DisplayMonitor m, i32 val) {
    if (m.pointer && m.pointer != FREED)
        (*DisplayMonitor_refreshRateMut(m)) = val;
}

bool DisplayMonitor_getHdrSupported(DisplayMonitor m) {
    return (m.pointer && m.pointer != FREED) ? DisplayMonitor_hdrSupported(m) : false;
}

fn DisplayMonitor_setHdrSupported(DisplayMonitor m, bool val) {
    if (m.pointer && m.pointer != FREED)
        (*DisplayMonitor_hdrSupportedMut(m)) = val;
}

f32 DisplayMonitor_getDpi(DisplayMonitor m) {
    return (m.pointer && m.pointer != FREED) ? DisplayMonitor_dpi(m) : 1.0f;
}

fn DisplayMonitor_setDpi(DisplayMonitor m, f32 val) {
    if (m.pointer && m.pointer != FREED)
        (*DisplayMonitor_dpiMut(m)) = val;
}
