/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_freelist.h"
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

// NONMATCHING: 883 bytes as the base, 218 instructions against 217, 161 the same text; the growth's
// loop (0x5f004 to 0x5f0ca) is the base's but for registers and the exit value, which the base makes
// behind the loop (0x5f053 to 0x5f05c) and this ahead of it. Left: the registers, from the map's
// address (a frame slot at 0x5ef21 in the base, r13 here) and the array's (r13 at 0x5ef5d in the
// base, rsi here, spilled over the growth's call), so the frame's slots (the mode at rbp - 0x84 in
// the base, rbp - 0x7c here).
void hknpWorld::FUN_0005eec0(u32 bodyId, const hknpMassDistribution &massDistribution, int mode)
{
    SetBodyMassDistributionCommand command(bodyId, massDistribution);
    const hknpBody &body = bodyManager.bodies[bodyId];

    PointerMap &recordIndices = bodyManager.recordIndices48;
    const PointerMap::Iterator it = recordIndices.FUN_00013ad0(hkUlong(bodyId));
    /* The array is taken ahead of the test, for both ways (0x5ef5d; read
     * through at 0x5f082 and 0x5f004). */
    hknpMassDistributionFreeListArray &massDistributions = bodyManager.massDistributions;
    if (recordIndices.isValid(it)) {
        hknpMassDistributionId id;
        id.value = u32(recordIndices.getValue(it));
        massDistributions[id] = massDistribution;
    } else {
        const hknpMassDistributionId id = massDistributions.allocate(massDistribution);
        recordIndices.FUN_000138a0(hkContainerHeapAllocator::get(), hkUlong(bodyId),
                                   hkUlong(id.value));
    }

    if (!(body.flags & 1) && mode != 2) {
        if (!(body.flags & 9)) {
            FUN_0004e0c0(bodyId);
        }
        FUN_0004bcd0(body.motionId);
    }
    signals.bodyChangedSignal.fire(this, bodyId);
}
