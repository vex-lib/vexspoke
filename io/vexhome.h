#ifndef IO_VEXHOME_H
#define IO_VEXHOME_H

#include "vex.h"

/**
 * io/vexhome.h, per-user vexgraph layout policy above re File.
 *
 * VexHome resolves the host's user-data root and derives the
 * projects/logs/fonts/placeholder/cache paths. It creates directories through
 * re/io/file; it owns no storage primitive of its own.
 */

const utf8 *VexHome_root();
const utf8 *VexHome_projects();
const utf8 *VexHome_logs();
const utf8 *VexHome_fonts();
const utf8 *VexHome_placeholder();
const utf8 *VexHome_cache(const utf8 *subsystem);
const utf8 *VexHome_cacheIndex(const utf8 *subsystem);
bool VexHome_cacheEnsure(const utf8 *subsystem);
bool VexHome_ensure();
const utf8 *VexHome_defaultLogPath();

#endif
