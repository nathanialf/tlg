/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* Slots 0 and 1 of its vtable (0x16a5090): the components' references
 * released, the velocity damper and the device status before the tyre
 * marks, then the arrays. The class's key function: the deleting
 * destructor (0x162580) comes first, then the complete one (0x1625d0). */
hknpVehicleInstance::~hknpVehicleInstance()
{
    if (data) {
        data->removeReference();
    }
    if (driverInput) {
        driverInput->removeReference();
    }
    if (steering) {
        steering->removeReference();
    }
    if (engine) {
        engine->removeReference();
    }
    if (transmission) {
        transmission->removeReference();
    }
    if (brake) {
        brake->removeReference();
    }
    if (suspension) {
        suspension->removeReference();
    }
    if (aerodynamics) {
        aerodynamics->removeReference();
    }
    if (wheelCollide) {
        wheelCollide->removeReference();
    }
    if (velocityDamper) {
        velocityDamper->removeReference();
    }
    if (deviceStatus) {
        deviceStatus->removeReference();
    }
    if (tyreMarks) {
        tyreMarks->removeReference();
    }
}
