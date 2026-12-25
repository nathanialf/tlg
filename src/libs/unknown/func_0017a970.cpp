/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* derived name: the convex against composite timers written when they ran:
 * the box query with its hits and sort, the contact cache's reuse and
 * check with their counts, the children's timers, then the whole. */
void FUN_0017a970(const CompositeTimers0017a970 &timers, ThreadBuffer &stream)
{
    if (!timers.total.value) {
        return;
    }
    addMarker(stream, "YtCvxVsComposite");
    timers.query.addToStream(stream);
    if (timers.reuse.reuseContactCache.value) {
        timers.reuse.addToStream(stream);
    }
    timers.check.addToStream(stream);
    FUN_0017a680(timers.children, stream);
    addTimer(stream, timers.total);
}
