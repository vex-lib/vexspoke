#include "vex.h"
#include "system/system.h"
#include "re/primitive/vex-string.h"
#include "nio/vexspoke_memory.h"
#include "re/type/re_type.h"

#include "cli/console.h"
#include "input/key.h"
#include "input/mouse.h"
#include "input/touch.h"
#include "time/nanotime.h"
#include "io/file/file.h"

extern utf8 **environ; /** the process environment table (libc-owned) */

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: System
 * ============================================================================
 * Unified native system information, discovery, and display subsystem boot
 * entry. System_initializeAll is the init-once boot seam that starts the
 * engine subsystems (NanoTime, Console, Key, Mouse, Touch, HotFile watcher)
 * in dependency order; the VFS boots later in darling once paths resolve.
 * Procedural, owns no struct; all state lives in the subsystems it boots.
 *
 * System also owns the process-environment surface (System_getEnvironment /
 * System_getEnvValue). One class owns envs: the environment is explicit session
 * context, captured once and read by name, never an ambient getenv at the call
 * site.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * MODULE: System (system/system.c)
 * ============================================================================
 * Unified native system information, discovery, and display subsystem
 *
 * STRUCT FIELDS: none, procedural (operates on engine subsystems (init-once boot))
 *
 * MODULE STATE (file-local, the captured environment):
 * ----------------------------------------------------------------------------
 *   sEntries    // owned "NAME=VALUE" snapshot of the environment
 *   sEntryCount // number of entries in sEntries
 *   sDebugPath  // owned debug / current-workflow source path
 *   sExportPath // owned manifest-derived export destination path
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - System_initializeAll()
 * Environment:
 *   - System_getEnvironment(debugpath, exportpath) : capture + bind both paths
 *   - System_getEnvValue(name)                      : borrowed value or null
 *   - System_hasEnv(name)                           : presence test
 *   - System_freeEnvironment()                  : release the capture (idempotent)
 * Private helpers (file-local):
 *   - duplicateText(text) : owned copy or null
 *   - releaseEnvState() : free the capture and reset to empty
 * ============================================================================
 */


fn System_initializeAll() {
    NanoTime_init();
    Console_init();
    Key_init();
    Mouse_init();
    Touch_init();

    HotFileSys_init();
}

/**
 * The process environment is owned by System, not a separate Env class. One
 * class handles envs. System_getEnvironment binds the debug source and the
 * manifest-derived export destination up front and captures the values a run
 * sees once; System_getEnvValue reads that snapshot by name. Nothing is
 * resolved from the CWD or a hidden default, env access is a function of the
 * arguments, not of the launch environment. This shape is deliberate.
 */
;;INTENTION("environment is owned by System as explicit session context, not an ambient global; both paths are caller-supplied strings per the Conflict Triage Law managed-argument rule")

static utf8 **sEntries = nullptr; /** owned "NAME=VALUE" snapshot */
static bytes sEntryCount = 0; /** entries in sEntries */
static utf8 *sDebugPath = nullptr; /** owned debug / current-workflow path */
static utf8 *sExportPath = nullptr; /** owned manifest-derived export path */

static utf8 *duplicateText(string text) {
    if (text == nullptr)
        return nullptr;
    bytes length = strlen(text);
    utf8 *copy = (utf8*) MemoryArena_alloc(Vexspoke_arena(), TYPE_BYTE_ARRAY, length + 1u);
    if (copy != nullptr)
        memcpy(copy, text, length + 1u);
    return copy;
}

static fn releaseEnvState() {
    for (bytes i = 0; i < sEntryCount; ++i)
        MemoryArena_free(Vexspoke_arena(), sEntries[i]);
    MemoryArena_free(Vexspoke_arena(), sEntries);
    MemoryArena_free(Vexspoke_arena(), sDebugPath);
    MemoryArena_free(Vexspoke_arena(), sExportPath);
    sEntries = nullptr;
    sEntryCount = 0;
    sDebugPath = nullptr;
    sExportPath = nullptr;
}

bool System_getEnvironment(string debugpath, string exportpath) {
    if (debugpath == nullptr || debugpath[0] == '\0' ||
        exportpath == nullptr || exportpath[0] == '\0')
        return false;
    bytes count = 0;
    while (environ != nullptr && environ[count] != nullptr)
        ++count;
    if (count > SIZE_MAX / sizeof(utf8*))
        return false;
    utf8 **entries = nullptr;
    if (count != 0) {
        entries = (utf8**) MemoryArena_alloc(Vexspoke_arena(), TYPE_BYTE_ARRAY, count * sizeof(utf8*));
        if (entries == nullptr)
            return false;
        memset(entries, 0, count * sizeof(utf8*));
    }
    for (bytes i = 0; i < count; ++i) {
        entries[i] = duplicateText(environ[i]);
        if (entries[i] == nullptr) {
            for (bytes j = 0; j < i; ++j)
                MemoryArena_free(Vexspoke_arena(), entries[j]);
            MemoryArena_free(Vexspoke_arena(), entries);
            return false;
        }
    }
    utf8 *debug = duplicateText(debugpath);
    utf8 *exported = duplicateText(exportpath);
    if (debug == nullptr || exported == nullptr) {
        for (bytes i = 0; i < count; ++i)
            MemoryArena_free(Vexspoke_arena(), entries[i]);
        MemoryArena_free(Vexspoke_arena(), entries);
        MemoryArena_free(Vexspoke_arena(), debug);
        MemoryArena_free(Vexspoke_arena(), exported);
        return false;
    }
    releaseEnvState();
    sEntries = entries;
    sEntryCount = count;
    sDebugPath = debug;
    sExportPath = exported;
    return true;
}

string System_getEnvValue(string name) {
    if (name == nullptr || name[0] == '\0')
        return nullptr;
    bytes length = strlen(name);
    for (bytes i = 0; i < sEntryCount; ++i) {
        string entry = sEntries[i];
        if (string_startsWith(entry, name, length) && entry[length] == '=')
            return entry + length + 1;
    }
    return nullptr;
}

bool System_hasEnv(string name) {
    return System_getEnvValue(name) != nullptr;
}

fn System_freeEnvironment() {
    releaseEnvState();
}
