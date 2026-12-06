/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* Slots 0 and 1 of its vtable (0x16a4d50): the references the snapshot
 * took when it was made released (each body's shape, the world's stream
 * allocator and libraries, each constraint's data), the bodies, names and
 * motions dropped, then the members' destructors, the last declared
 * first. The class's key function: the deleting destructor (0x15bf50)
 * comes first, then the complete one (0x15bfa0). */
hknpWorldSnapshot::~hknpWorldSnapshot()
{
    const int numBodies = bodies.getSize();
    for (int i = 0; i < numBodies; i++) {
        if (const hknpShape *shape = bodies[i].shape) {
            shape->removeReference();
        }
    }
    bodies.clear();
    bodyNames.clear();
    motions.clear();
    if (hkReferencedObject *allocator =
            static_cast<hkReferencedObject *>(worldCinfo.persistentStreamAllocator)) {
        allocator->removeReference();
    }
    if (worldCinfo.materialLibrary) {
        worldCinfo.materialLibrary->removeReference();
    }
    if (worldCinfo.motionPropertiesLibrary) {
        worldCinfo.motionPropertiesLibrary->removeReference();
    }
    if (worldCinfo.qualityLibrary) {
        worldCinfo.qualityLibrary->removeReference();
    }
    for (int i = 0; i < constraints.getSize(); i++) {
        constraints[i].constraintData->removeReference();
    }
}
