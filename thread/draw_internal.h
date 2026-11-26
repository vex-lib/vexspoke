#ifndef THREAD_DRAW_INTERNAL_H
#define THREAD_DRAW_INTERNAL_H

#include "vex.h"
#include "thread/vexspoke_thread.h"

/** Rendering worker slot pairing a draw role tag with its supervised thread. */
typedef struct RoleSlot {
    i32 role;
    Thread *worker;
} RoleSlot;

#endif
