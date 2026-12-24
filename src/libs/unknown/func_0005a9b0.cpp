/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* Every trigger's event is dispatched, one entered as often as left with a
 * status of its own; an activation's only when its count is not zero. The
 * event is taken from its array again for the dispatch (0x5aa1b, 0x5ae2e). */
void RefArrays0005a340::flushEvents()
{
    for (int i = 0; i < triggerEvents.getSize(); i++) {
        const int count = triggerEvents[i].count;
        triggerEvents[i].event.status = count < 0    ? hknpTriggerEvent::EXITED
                                        : count == 0 ? hknpTriggerEvent::ENTERED_AND_EXITED
                                                     : hknpTriggerEvent::ENTERED;
        RefArrays0005a230::dispatchEvent(triggerEvents[i].event);
    }
    triggerEvents.clear();
    for (int i = 0; i < activationEvents.getSize(); i++) {
        const int count = activationEvents[i].count;
        if (count != 0) {
            activationEvents[i].event.activated = count > 0;
            RefArrays0005a230::dispatchEvent(activationEvents[i].event);
        }
    }
    activationEvents.clear();
}
