#include "vex.h"
#include "nio/vexspoke_memory.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: VexspokeMemory (vexspoke/nio/vexspoke_memory.c)
 * ============================================================================
 * Per-library MemoryArena owner for Vexspoke, backed by Relational Engine's
 * MemoryPool. Starts at zero OS pages and grows on demand until OS OOM.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * MODULE: VexspokeMemory (nio/vexspoke_memory)
 * ============================================================================
 * Lazily creates and shuts down Vexspoke's dedicated MemoryArena.
 * ============================================================================
 */

static MemoryArena *s_vexspokeArena = nullptr;

/** Lazily create and return Vexspoke's page-pooled MemoryArena. */
MemoryArena *Vexspoke_arena() {
    if (s_vexspokeArena == nullptr)
        s_vexspokeArena = MemoryArena_createPages(0);
    return s_vexspokeArena;
}

/** Destroy Vexspoke's MemoryArena and return all pages to MemoryPool. */
fn Vexspoke_arenaShutdown() {
    if (s_vexspokeArena != nullptr) {
        MemoryArena_destroy(s_vexspokeArena);
        s_vexspokeArena = nullptr;
    }
}
