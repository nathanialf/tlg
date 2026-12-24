/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

// NONMATCHING: 98 of 99 by shape, 346 bytes for 330, one class: `this` and `mode` trade r15
// and r12. Ten of the sixteen bytes are r12's longer addresses (the first at 0x5f266), six
// the nop ahead of the walk. The allocator takes the longer range first: `mode` lives 54
// instructions of 16 slots each, 864, erased copies counted, against the signal walk's
// 848 (docs/NOTES.md, Round 67A); the base's registers are those of the walk taken first.
// The record's removal as an inline function (0x160660 holds the same statements) gives
// the same bytes.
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
