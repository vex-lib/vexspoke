#ifndef SYSTEM_SYSTEM_H
#define SYSTEM_SYSTEM_H


/**
 * system/system.h, Unified native system information, discovery, and display subsystem
 * (Legacy: darling/system/ * in anti Java engine)
 */

#include "vex.h"
#include "system/discovery.h"
#include "system/display_info.h"
#include "system/display_monitor.h"
#include "system/hardware_info.h"
#include "system/graphics_info.h"
#include "system/app_detect.h"
#include "system/browser.h"
#include "system/capture_tool.h"
#include "system/process_probe.h"

/**
 * Master initializer: boots all core engine subsystems (time, input, cli, io).
 * Called exactly once at process start.
 */
fn System_initializeAll();

;;INTENTION("System is the ONE process-environment handler; explicit session context snapshot, never ambient getenv")
/**
 * --- Environment (the ONE process-environment handler) ------
 * The environment is explicit session context, never an ambient global read.
 * System_getEnvironment binds the debug source and the manifest-derived export
 * destination up front and captures the values a run sees once; every later read
 * is System_getEnvValue("VAR") against that snapshot, no CWD, no hidden default.
 */
bool System_getEnvironment(string debugpath, string exportpath);
string System_getEnvValue(string name);
bool System_hasEnv(string name);
fn System_freeEnvironment();

#endif
