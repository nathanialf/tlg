/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

/* derived name: the body's record of the id map given back to the free
 * list when it has one; for a body without flag 1, and a mode that is not
 * 2, its motion updated (0x4bcd0); then the body-changed signal, whose walk
 * is in line. */
void hknpWorld::FUN_0005f240(u32 bodyId, int mode)
{
    PointerMap &recordIndices = bodyManager.recordIndices48;
    const PointerMap::Iterator it = recordIndices.FUN_00013ad0(hkUlong(bodyId));
    if (recordIndices.isValid(it)) {
        const int index = int(recordIndices.getValue(it));
        const int nextFree = bodyManager.firstFreeRecord68;
        hknpBodyManager::Record48 &record = bodyManager.records58[index];
        record.vector0 = _mm_blend_ps(record.vector0, D_14b2060[1], 8);
        record.nextFree = nextFree;
        bodyManager.firstFreeRecord68 = index;
        recordIndices.FUN_00013c10(it);
    }

    const hknpBody &body = bodyManager.bodies[bodyId];
    if (!(body.flags & 1) && mode != 2) {
        if (!(body.flags & 9)) {
            FUN_0004e0c0(bodyId);
        }
        FUN_0004bcd0(body.motionId);
    }
    signals.bodyChangedSignal.fire(this, bodyId);
}
