/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The command of a body's mass distribution set (derived names): primary
 * type 2, secondary type 20, 64 bytes padded; the distribution after the
 * body's id, built new (every byte 0xff) and then assigned. */
struct SetBodyMassDistributionCommand : public hkCommand /* derived name */
{
    SetBodyMassDistributionCommand(u32 id, const hknpMassDistribution &distribution)
        : hkCommand(64, 2, 20), bodyId(id)
    {
        massDistribution = distribution;
    }

    u32 bodyId;
    hknpMassDistribution massDistribution;
};

// NONMATCHING: 883 bytes and 217 instructions as the base, 134 the same text; the new record's
// copy (0x5f0f7 to 0x5f121) is the base's. Left: the growth's linking loop (0x5f004 to 0x5f0ca),
// where the base has only the array's data pointer ahead of the inner guard and blends each record
// in the loop and the last one behind it, and this blends the first record ahead of the guard; the
// frame (the mode at rbp - 0x84 in the base, rbp - 0x78 here); the registers from 0x5eeda.
void hknpWorld::FUN_0005eec0(u32 bodyId, const hknpMassDistribution &massDistribution, int mode)
{
    SetBodyMassDistributionCommand command(bodyId, massDistribution);
    const hknpBody &body = bodyManager.bodies[bodyId];

    PointerMap &recordIndices = bodyManager.recordIndices48;
    const PointerMap::Iterator it = recordIndices.FUN_00013ad0(hkUlong(bodyId));
    if (recordIndices.isValid(it)) {
        const int index = int(recordIndices.getValue(it));
        *reinterpret_cast<hknpMassDistribution *>(&bodyManager.records58[index]) = massDistribution;
    } else {
        hkArray<hknpBodyManager::Record48> &records = bodyManager.records58;
        if (bodyManager.firstFreeRecord68 < 0) {
            const int oldCapacity = records.getSize();
            const int newCapacity =
                hkMath::max2(oldCapacity + 8, oldCapacity ? 2 * oldCapacity : 1);
            const int numNew = newCapacity - oldCapacity;
            records.reserveExactly(newCapacity);
            records.expandByUnchecked(numNew);
            const int last = newCapacity - 1;
            if (oldCapacity <= last) {
                int i = oldCapacity;
                for (; i < last; i++) {
                    hknpBodyManager::Record48 &record = records[i];
                    record.vector0 = _mm_blend_ps(record.vector0, D_14b2060[1], 8);
                    record.nextFree = i + 1;
                }
                hknpBodyManager::Record48 &record = records[i];
                record.vector0 = _mm_blend_ps(record.vector0, D_14b2060[1], 8);
                record.nextFree = bodyManager.firstFreeRecord68;
            }
            bodyManager.firstFreeRecord68 = oldCapacity;
        }
        const int index = bodyManager.firstFreeRecord68;
        bodyManager.firstFreeRecord68 = records[index].nextFree;
        new (&records[index]) hknpMassDistribution(massDistribution);
        recordIndices.FUN_000138a0(hkContainerHeapAllocator::get(), hkUlong(bodyId),
                                   hkUlong(u32(index)));
    }

    if (!(body.flags & 1) && mode != 2) {
        if (!(body.flags & 9)) {
            FUN_0004e0c0(bodyId);
        }
        FUN_0004bcd0(body.motionId);
    }
    signals.bodyChangedSignal.fire(this, bodyId);
}
