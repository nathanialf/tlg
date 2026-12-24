/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

// NONMATCHING: 557 of 1550 bytes: the base holds the base class's slot 5 (0x6b820) in line at
// 0x5a535 to 0x5a979, where this calls it.
void RefArrays0005a340::FUN_0005a3a0(const hkCommand &command)
{
    if (command.secondaryType == 0) {
        const hknpTriggerEvent &event = reinterpret_cast<const hknpTriggerEvent &>(command);
        const int change = event.exited ? -1 : 1;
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
    } else if (command.secondaryType == 10) {
        const hknpBodyActivationEvent &event =
            reinterpret_cast<const hknpBodyActivationEvent &>(command);
        const int change = event.activated ? 1 : -1;
        for (int i = 0; i < activationEvents.getSize(); i++) {
            MergedEvent<hknpBodyActivationEvent> &merged = activationEvents[i];
            if (merged.event.body.isSame(event.body)) {
                merged.count += change;
                return;
            }
        }
        activationEvents.pushBack(MergedEvent<hknpBodyActivationEvent>(event, change));
    } else {
        RefArrays0005a230::FUN_0006b820(command);
    }
}
