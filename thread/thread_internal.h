#ifndef THREAD_INTERNAL_H
#define THREAD_INTERNAL_H

#include "vex.h"
#include "thread/vexspoke_thread.h"
#include "struct/array.h"

/** Worker-thread instance state with atomic lifecycle flag, platform handle, and task ring. */
struct ThreadData {
    _Atomic i32 state;
    u64 typeId;
    thread platform;
    bool platformStarted;
    RingBuffer queue;
    Thread_Job job;
    bool tickWhenIdle;
    bool core;
};

#endif
