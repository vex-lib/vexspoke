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

/** SLOT RECORD (owned by AppDetect, Rule 3 co-location): one known tool. */
typedef struct AppSlot {
    const utf8 *name; /** canonical executable/bundle name (lowercase) */
    const utf8 *altProcs; /** space-separated alt proc basenames; NULL = none */
    const utf8 *displayName; /** human label */
    const utf8 *note; /** what it is / where it lands; NULL when none */
} AppSlot;

/** The detection class, singleton handle; state lives in static rows. */
typedef struct AppDetect {
    u32 reserved; /** signature; no mutable state */
} AppDetect;

/**
 * --- Constructor ---
 * Returns the shared detection handle (static, zero-init, never NULL).
 */
AppDetect *AppDetect_shared();

/**
 * --- Core functions (POSIX probes, no exec) ---
 * Full first PATH match for a bare command name, e.g. "opencode".
 * Resolves like `which` (getenv PATH, colon-separated, X_OK). Returns
 * false when not found or scratch too small; true + NUL-terminated path.
 */
bool AppDetect_which(const AppDetect *self, const utf8 *name,
                     utf8 *outBuf, bytes outCap);
/** true when `name` resolves on PATH (AppDetect_which, any location). */
bool AppDetect_isOnPath(const AppDetect *self, const utf8 *name);
/**
 * true when an app bundle exists: /Applications/<Name>.app
 * (display-name case-insensitive prefix match).
 */
bool AppDetect_isAppBundle(const AppDetect *self, const utf8 *name);
/**
 * Composite installed-check for a registry slot: PATH match, or a bundle
 * in /Applications for the slot's display name. False on NULL args.
 */
bool AppDetect_isInstalled(const AppDetect *self, const AppSlot *slot);
/**
 * Live process check for a registry slot: the slot's executable name or
 * any altProcs entry has a match in the process table right now
 * (case-insensitive basename; darwin libproc). False on NULL args and on
 * platforms without process enumeration.
 */
bool AppDetect_isRunning(const AppDetect *self, const AppSlot *slot);

/** --- Registry (L1 rows from src/system/data/apps.inc) --- */
u32 AppDetect_count(const AppDetect *self);
const AppSlot *AppDetect_at(const AppDetect *self, u32 i);
const AppSlot *AppDetect_get(const AppDetect *self, const utf8 *name);

/** --- Getters (Rule 24; null-safe; setters omitted, immutable rows) --- */
const utf8 *AppDetect_getName(const AppDetect *self, const AppSlot *slot);
const utf8 *AppDetect_getAltProcs(const AppDetect *self, const AppSlot *slot);
const utf8 *AppDetect_getDisplayName(const AppDetect *self, const AppSlot *slot);
const utf8 *AppDetect_getNote(const AppDetect *self, const AppSlot *slot);

#endif