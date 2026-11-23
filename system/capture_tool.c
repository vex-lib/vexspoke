#include "vex.h"
#include "system/capture_tool.h"
#include "system/process_probe.h"
#include "re/primitive/char_sequence.h"


;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: CaptureTool
 * ============================================================================
 * The capture/recording directory: a singleton registry of 15 static
 * descriptor rows over the capture-capable tools of the platform (OBS,
 * QuickTime Player, the macOS Screenshot utility, Screen Studio, CleanShot X,
 * Kap, Loom, ScreenFlow, Camtasia, Filmage, Zoom, Voice Memos, Loopback,
 * plus the BlackHole / Soundflower CoreAudio HAL virtual-audio drivers).
 * Each row is probed live through ProcessProbe: process rows match the
 * executable basename, driver rows scan the plugin directory. No fork/exec,
 * no permission prompts, no allocation; liveness answers are honest
 * proxies, a running tool may or may not be capturing.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: CaptureTool (system/capture_tool)
 * process/driver liveness; extendable with zero code changes)
 * ============================================================================
 * The capture/recording directory: 15 static descriptor rows over the
 * capture-capable tools of the platform (OBS, QuickTime Player, the
 * macOS Screenshot utility, Screen Studio, CleanShot X, Kap, Loom,
 * ScreenFlow, Camtasia, Filmage, Zoom, Voice Memos, Loopback, plus the
 * BlackHole / Soundflower CoreAudio HAL virtual-audio drivers). Each row
 * is probed live: process rows match the executable basename, driver
 * rows scan the plugin directory. No fork/exec, no permission prompts,
 * no allocation.
 *
 * STRUCT FIELDS (Mirroring system/capture_tool.h, exactly this file's
 * class):
 * ----------------------------------------------------------------------------
 *   u32 reserved;  // singleton marker; no mutable state, all data
 *                       // lives in the static const CaptureSlot rows
 *
 * SLOT RECORD (CaptureSlot, Rule 3 co-location, zero behavior of its own):
 * ----------------------------------------------------------------------------
 *   const utf8 *slug;         // canonical key, e.g. "obs"
 *   const utf8 *displayName;  // human label, e.g. "OBS Studio"
 *   const utf8 *procKey;      // executable basename; NULL = driver row
 *   const utf8 *driverDir;    // plugin dir scanned; NULL = process row
 *   CaptureKind kind;         // CAPTURE_KIND_SCREEN / STREAM / AUDIO
 *   const utf8 *note;         // caveat; NULL when none
 *
 * PRIVATE HELPERS (data only, per-field roles = the SLOT RECORD above):
 * ----------------------------------------------------------------------------
 *   kCaptureTools[], src/system/data/capture_tools.inc (15 hand-curated
 *                     rows, included ONLY by capture_tool.c)
 *   kCaptureToolCount, row count constant
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Constructor:
 *   - CaptureTool_shared() : singleton directory handle
 *
 * Core Functions:
 *   - CaptureTool_count / at / get(self, ...) : registry access
 *   - CaptureTool_isInstalled(self, slot)     : process alive OR driver loaded
 *   - CaptureTool_isRunning(self, slot)       : process alive now (proxy for
 *                                               "recording right now"; false
 *                                               for driver rows)
 *   - CaptureTool_countRunning(self, kind)    : live count per kind
 *   - CaptureTool_countRunningAll(self)       : live count, any kind
 *
 * Getters (Rule 24; null-safe. Setters omitted, immutable rows, waiver):
 *   - CaptureTool_getSlug / getDisplayName / getProcKey / getDriverDir /
 *     getKind / getNote(self, slot)
 * ============================================================================
 */

;;GETTER
static inline const utf8 * CaptureSlot_displayName(const CaptureSlot *s)
{
    return (*s).displayName;
}
;;GETTER
static inline const utf8 * CaptureSlot_driverDir(const CaptureSlot *s)
{
    return (*s).driverDir;
}
;;GETTER
static inline CaptureKind CaptureSlot_kind(const CaptureSlot *s)
{
    return (*s).kind;
}
;;GETTER
static inline const utf8 * CaptureSlot_note(const CaptureSlot *s)
{
    return (*s).note;
}
;;GETTER
static inline const utf8 * CaptureSlot_procKey(const CaptureSlot *s)
{
    return (*s).procKey;
}
;;GETTER
static inline const utf8 * CaptureSlot_slug(const CaptureSlot *s)
{
    return (*s).slug;
}

;;INTENTION("macOS hides other apps' active ScreenCaptureKit sessions by design, no public API reveals 'the system is recording'. This class honestly reports tool liveness (OBS alive => could be capturing); a true privacy-dot signal would need private API and is out of scope")
;;INTENTION("drivers (BlackHole/Soundflower) have no process, liveness answers false by contract; isInstalled probes the HAL plugin dir instead")
;;INTENTION("proc basenames are hand-curated and version-sensitive (Camtasia 2023); a miss degrades to not-running, never to a wrong 'recording' claim, single-process rows keep false positives at zero")

#include "system/data/capture_tools.inc"

static const u32 kCaptureToolCount =
    (u32)(sizeof(kCaptureTools) / sizeof(kCaptureTools[0]));

/** CONSTRUCTORS */

CaptureTool *CaptureTool_shared() {
    static CaptureTool sCaptureShared;
    return &sCaptureShared;
}

/** CORE FUNCTIONS */

u32 CaptureTool_count(const CaptureTool *self) {
    if (!self)
        return 0;
    return kCaptureToolCount;
}

const CaptureSlot *CaptureTool_at(const CaptureTool *self, u32 i) {
    if (!self || i >= kCaptureToolCount)
        return nullptr;
    return &kCaptureTools[i];
}

const CaptureSlot *CaptureTool_get(const CaptureTool *self, const utf8 *slug) {
    if (!self || !slug || (*slug) == '\0')
        return nullptr;
    for (u32 i = 0; i < kCaptureToolCount; i++) {
        if (kCaptureTools[i].slug && CharSequence_equals(CharSequence_cstr(kCaptureTools[i].slug), CharSequence_cstr(slug)))
            return &kCaptureTools[i];
    }
    return nullptr;
}

bool CaptureTool_isInstalled(const CaptureTool *self, const CaptureSlot *slot) {
    if (!self || !slot)
        return false;
    const utf8 *procKey = CaptureSlot_procKey(slot);
    if (procKey && (*procKey) != '\0') {
        ProcessProbe *probe = ProcessProbe_shared();
        return ProcessProbe_isRunning(probe, procKey);
    }
    const utf8 *driverDir = CaptureSlot_driverDir(slot);
    if (driverDir && (*driverDir) != '\0') {
        ProcessProbe *probe = ProcessProbe_shared();
        return ProcessProbe_isDriverLoaded(probe, driverDir, CaptureSlot_slug(slot));
    }
    return false;
}

bool CaptureTool_isRunning(const CaptureTool *self, const CaptureSlot *slot) {
    if (!self || !slot)
        return false;
    const utf8 *procKey = CaptureSlot_procKey(slot);
    if (!procKey || (*procKey) == '\0')
        return false;
    ProcessProbe *probe = ProcessProbe_shared();
    return ProcessProbe_isRunning(probe, procKey);
}

u32 CaptureTool_countRunning(const CaptureTool *self, CaptureKind kind) {
    if (!self)
        return 0;
    u32 running = 0;
    for (u32 i = 0; i < kCaptureToolCount; i++) {
        if (kCaptureTools[i].kind == kind && CaptureTool_isRunning(self, &kCaptureTools[i]))
            running++;
    }
    return running;
}

u32 CaptureTool_countRunningAll(const CaptureTool *self) {
    if (!self)
        return 0;
    u32 running = 0;
    for (u32 i = 0; i < kCaptureToolCount; i++) {
        if (CaptureTool_isRunning(self, &kCaptureTools[i]))
            running++;
    }
    return running;
}

/** GETTERS */

const utf8 *CaptureTool_getSlug(const CaptureTool *self, const CaptureSlot *slot) {
    (discard)self;
    return slot ? CaptureSlot_slug(slot) : nullptr;
}

const utf8 *CaptureTool_getDisplayName(const CaptureTool *self, const CaptureSlot *slot) {
    (discard)self;
    return slot ? CaptureSlot_displayName(slot) : nullptr;
}

const utf8 *CaptureTool_getProcKey(const CaptureTool *self, const CaptureSlot *slot) {
    (discard)self;
    return slot ? CaptureSlot_procKey(slot) : nullptr;
}

const utf8 *CaptureTool_getDriverDir(const CaptureTool *self, const CaptureSlot *slot) {
    (discard)self;
    return slot ? CaptureSlot_driverDir(slot) : nullptr;
}

CaptureKind CaptureTool_getKind(const CaptureTool *self, const CaptureSlot *slot) {
    if (!self || !slot)
        return CAPTURE_KIND_SCREEN;
    return CaptureSlot_kind(slot);
}

const utf8 *CaptureTool_getNote(const CaptureTool *self, const CaptureSlot *slot) {
    (discard)self;
    return slot ? CaptureSlot_note(slot) : nullptr;
}
