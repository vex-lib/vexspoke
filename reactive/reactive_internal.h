#ifndef REACTIVE_INTERNAL_H
#define REACTIVE_INTERNAL_H

#include "vex.h"
#include "reactive/reactive.h"

/** Single reactive observer entry pairing callback pointer and user context. */
typedef struct ReactiveObserver {
    any cb;
    any userdata;
} ReactiveObserver;

#endif
