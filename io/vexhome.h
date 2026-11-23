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

string VexHome_root();
string VexHome_projects();
string VexHome_logs();
string VexHome_fonts();
string VexHome_placeholder();
string VexHome_cache(string subsystem);
string VexHome_cacheIndex(string subsystem);
bool VexHome_cacheEnsure(string subsystem);
bool VexHome_ensure();
string VexHome_defaultLogPath();

#endif
