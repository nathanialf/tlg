/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* NONMATCHING: 575 bytes of 575, 151 of 159 instructions equal (measured
 * over b069baae7, round 2450X): every line is the base's but for ONE
 * exchange of two saved registers around the resize's call: the base holds
 * the map's address in r12 (0x167515, 0x167518, 0x167533, read at 0x167555)
 * and the filter's pointer in r14 (0x16751b, spilled at 0x16751e, read at
 * 0x167527); here the map is in r14 and the filter in r12, and the jump at
 * 0x167505 is one byte longer for it. The address of the allocator is
 * taken once in both (0x16750e). The order of the key's two assignments
 * was measured to change nothing here. */
/* The map's insert held inline (0x16753a to 0x1675e2): the pair's count
 * of disablings raised by one, then the dynamic body of the two whose
 * bounding radius is not the smaller has its pairs rebuilt (the second
 * unless the first is dynamic and the second is not smaller); the new
 * count returned (0x16763b). */
int hknpPairCollisionFilter::FUN_00167420(hknpWorld *world, u32 bodyIdA, u32 bodyIdB)
{
    hknpPairCollisionFilterMapPairFilterKeyOverrideType::Key key;
    key.bodyIdA = bodyIdA < bodyIdB ? bodyIdA : bodyIdB;
    key.bodyIdB = bodyIdA < bodyIdB ? bodyIdB : bodyIdA;
    const int count = disabledPairs.getWithDefault(key, 0) + 1;
    disabledPairs.FUN_00166dc0(hkContainerHeapAllocator::get(), key, count);

    const hknpBody &bodyA = world->bodyManager.bodies[bodyIdA];
    u32 bodyId = bodyIdB;
    if (bodyA.flags & 2) {
        const hknpBody &bodyB = world->bodyManager.bodies[bodyIdB];
        if (!(bodyB.flags & 2) || !(bodyB.radiusOfComCenteredBoundingSphere.getReal() <
                                    bodyA.radiusOfComCenteredBoundingSphere.getReal())) {
            bodyId = bodyIdA;
        }
    }
    world->FUN_0005bf80(bodyId);
    return count;
}

/* The reverse of the disabling: the pair's count of disablings lowered by
 * one when the map holds it; at zero the entry is removed and, when both
 * bodies are in the world and their boxes meet, the pair's collision
 * caches are rebuilt. The new count returned. The key's larger id is set
 * first: the other order trades the two ids' registers (0x16768b,
 * 0x167692). */
int hknpPairCollisionFilter::FUN_00167660(hknpWorld *world, u32 bodyIdA, u32 bodyIdB, int mode)
{
    hknpPairCollisionFilterMapPairFilterKeyOverrideType::Key key;
    key.bodyIdB = bodyIdA < bodyIdB ? bodyIdB : bodyIdA;
    key.bodyIdA = bodyIdA < bodyIdB ? bodyIdA : bodyIdB;
    int count = disabledPairs.getWithDefault(key, 0);
    if (count == 0) {
        return 0;
    }
    count--;
    if (count != 0) {
        disabledPairs.FUN_00166dc0(hkContainerHeapAllocator::get(), key, count);
        return count;
    }
    const hkUlong it = disabledPairs.findKey(key);
    if (disabledPairs.isValid(it)) {
        disabledPairs.FUN_00166fe0(it);
    }
    if (world->isBodyValid(bodyIdA) && world->isBodyValid(bodyIdB)) {
        const hkAabb16 &aabbA = world->bodyManager.previousAabbs.data[bodyIdA];
        const hkAabb16 &aabbB = world->bodyManager.previousAabbs.data[bodyIdB];
        if (!aabbA.disjoint(aabbB)) {
            hknpBodyIdPair pair;
            pair.bodyIdA.value = bodyIdA;
            pair.bodyIdB.value = bodyIdB;
            world->FUN_0005c120(&pair, 1, mode);
        }
    }
    return 0;
}
