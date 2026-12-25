/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* derived name: the timers of a composite's children written to the stream:
 * the shapes' data and leaves fetched, a cache created, the convex pair,
 * then the convex against a plane, the welding modifier and the modifiers
 * run, each when it ran. */
void FUN_0017a680(const ChildTimers0017a680 &timers, ThreadBuffer &HK_RESTRICT stream)
{
    addMarker(stream, "YtgetData");
    addTimer(stream, timers.getData);
    addMarker(stream, "YtgetLeafShapes");
    addTimer(stream, timers.getLeafShapes);
    addMarker(stream, "YtcreateNewCache");
    addTimer(stream, timers.createNewCache);
    timers.pair.addToStream(stream);
    if (timers.cvxVsPlane.value) {
        addMarker(stream, "YtCvxVsPlane");
        addTimer(stream, timers.cvxVsPlane);
    }
    if (timers.weldingModifier.value) {
        addMarker(stream, "YtweldingModifier");
        addTimer(stream, timers.weldingModifier);
    }
    if (timers.processModifiers.value) {
        addMarker(stream, "YtprocessModifiers");
        addTimer(stream, timers.processModifiers);
    }
}
