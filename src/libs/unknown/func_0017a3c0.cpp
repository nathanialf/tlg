/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* derived name: the convex against convex timers written to the stream:
 * the contact cache's check with its counts and timer, its reuse when it
 * ran, the GSK query with its counts, the pair's timer, the Jacobians'
 * build when it ran, then the whole. */
void FUN_0017a3c0(const ConvexTimers0017a3c0 &timers, ThreadBuffer &HK_RESTRICT stream)
{
    addMarker(stream, "YtCvxCvx");
    timers.check.addToStream(stream);
    if (timers.reuse.reuseContactCache.value) {
        timers.reuse.addToStream(stream);
    }
    timers.pair.addToStream(stream);
    if (timers.buildJac.value) {
        addMarker(stream, "YtbuildJac");
        addTimer(stream, timers.buildJac);
    }
    addTimer(stream, timers.total);
}
