/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

void RefArrays0005a340::dispatchEvent(const hkCommand &command)
{
    if (command.secondaryType != 0 && command.secondaryType != 10) {
        RefArrays0005a230::dispatchEvent(command);
        return;
    }
    if (command.secondaryType == 0) {
        const hknpTriggerEvent &event = static_cast<const hknpTriggerEvent &>(command);
        const int change = event.status == hknpTriggerEvent::ENTERED ? 1 : -1;
        for (int i = 0; i < triggerEvents.getSize(); i++) {
            MergedEvent<hknpTriggerEvent> &merged = triggerEvents[i];
            if (merged.event.bodies[0].isSame(event.bodies[0]) &&
                merged.event.bodies[1].isSame(event.bodies[1]) &&
                merged.event.shapeKeyA == event.shapeKeyA &&
                merged.event.shapeKeyB == event.shapeKeyB) {
                merged.count += change;
                return;
            }
        }
        triggerEvents.pushBack(MergedEvent<hknpTriggerEvent>(event, change));
    } else {
        const hknpBodyActivationEvent &event =
            static_cast<const hknpBodyActivationEvent &>(command);
        const int change = event.activated ? 1 : -1;
        for (int i = 0; i < activationEvents.getSize(); i++) {
            MergedEvent<hknpBodyActivationEvent> &merged = activationEvents[i];
            if (merged.event.body.isSame(event.body)) {
                merged.count += change;
                return;
            }
        }
        activationEvents.pushBack(MergedEvent<hknpBodyActivationEvent>(event, change));
    }
}
