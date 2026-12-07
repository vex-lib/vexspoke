#ifndef SYSTEM_APP_DETECT_H
#define SYSTEM_APP_DETECT_H

#include "vex.h"

/**
 * system/app_detect.h, local application detection (R1 capability probe).
 *
 * Answers "is this developer tool installed AND is it alive?" for the
 * engine: PATH scans for CLIs, /Applications bundle checks, live process
 * probes via ProcessProbe, and a hand-curated L1 registry of the
 * known-tool slots (opencode, codex, claude, t3-code, cursor, hermes,
 * nous, grok, gemini, aider, goose, cline, qwen-code, continue, ...).
 * Pure POSIX libc + libproc, no exec, no subprocess, no allocation;
 * caller-owned scratch everywhere.
 *
 * "flags" is NOT in the registry: the owner named it but no public tool
 * could be pinned down; add a row when its repo/installer is confirmed.
 */

/**
 * SLOT RECORD (owned by AppDetect, Rule 3 co-location): one known tool.
 *
 * string name        - canonical executable/bundle name (lowercase)
 * string altProcs    - space-separated alt proc basenames; nullptr = none
 * string displayName - human label
 * string note        - what it is / where it lands; nullptr when none
 */
typedef struct AppSlot {
    string name;
    string altProcs;
    string displayName;
    string note;
} AppSlot;

/**
 * The detection class, singleton handle; state lives in static rows.
 *
 * u32 reserved - signature; no mutable state
 */
typedef struct AppDetect {
    u32 reserved;
} AppDetect;

/**
 * --- Constructor ---
 * Returns the shared detection handle (static, zero-init, never nullptr).
 */
AppDetect *AppDetect_shared();

/**
 * --- Core functions (POSIX probes, no exec) ---
 * Full first PATH match for a bare command name, e.g. "opencode".
 * Resolves like `which` (getenv PATH, colon-separated, X_OK). Returns
 * false when not found or scratch too small; true + NUL-terminated path.
 */
bool AppDetect_which(readonly AppDetect *self, string name,
                     utf8 *outBuf, bytes outCap);
/** true when `name` resolves on PATH (AppDetect_which, any location). */
bool AppDetect_isOnPath(readonly AppDetect *self, string name);
/**
 * true when an app bundle exists: /Applications/<Name>.app
 * (display-name case-insensitive prefix match).
 */
bool AppDetect_isAppBundle(readonly AppDetect *self, string name);
/**
 * Composite installed-check for a registry slot: PATH match, or a bundle
 * in /Applications for the slot's display name. False on nullptr args.
 */
bool AppDetect_isInstalled(readonly AppDetect *self, readonly AppSlot *slot);
/**
 * Live process check for a registry slot: the slot's executable name or
 * any altProcs entry has a match in the process table right now
 * (case-insensitive basename; darwin libproc). False on nullptr args and on
 * platforms without process enumeration.
 */
bool AppDetect_isRunning(readonly AppDetect *self, readonly AppSlot *slot);

/** --- Registry (L1 rows from src/system/data/apps.inc) --- */
u32 AppDetect_count(readonly AppDetect *self);
readonly AppSlot *AppDetect_at(readonly AppDetect *self, u32 i);
readonly AppSlot *AppDetect_get(readonly AppDetect *self, string name);

/** --- Getters (Rule 24; null-safe; setters omitted, immutable rows) --- */
string AppDetect_getName(readonly AppDetect *self, readonly AppSlot *slot);
string AppDetect_getAltProcs(readonly AppDetect *self, readonly AppSlot *slot);
string AppDetect_getDisplayName(readonly AppDetect *self, readonly AppSlot *slot);
string AppDetect_getNote(readonly AppDetect *self, readonly AppSlot *slot);

#endif