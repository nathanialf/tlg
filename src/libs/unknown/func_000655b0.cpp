/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

/* Two bodies of a pair, both in an island or active: two inactive ones
 * join their islands, an inactive one paired with an active one has its
 * island activated; a static body links nothing. The first body's test is held as inactive and the second's as fixed: the
 * base keeps the two apart, the first in bl over the second's jump (0x65606,
 * 0x65614); two tests of one sense come out as one mask of both flags. */
void hknpWorldObject4f8::FUN_000655b0(int bodyIdA, int bodyIdB) /* derived name */
{
    const hknpBody &bodyA = world->bodyManager.bodies[bodyIdA];
    const int islandA = int(bodyA.indexIntoActiveListOrDeactivatedIslandId);
    if (islandA == 0x7fffffff) {
        return;
    }
    const hknpBody &bodyB = world->bodyManager.bodies[bodyIdB];
    const int islandB = int(bodyB.indexIntoActiveListOrDeactivatedIslandId);
    if (islandB == 0x7fffffff) {
        return;
    }
    const bool inactiveA = (bodyA.flags & (hknpBody::IS_STATIC | hknpBody::IS_ACTIVE)) == 0;
    const bool fixedB = (bodyB.flags & (hknpBody::IS_STATIC | hknpBody::IS_ACTIVE)) != 0;
    if (inactiveA && !fixedB) {
        if (islandA != islandB) {
            FUN_000656e0(islandA, islandB);
        }
    } else if (inactiveA && (bodyB.flags & hknpBody::IS_ACTIVE)) {
        activateGroup(unknown18[islandA]);
    } else if ((bodyA.flags & hknpBody::IS_ACTIVE) && !fixedB) {
        activateGroup(unknown18[islandB]);
    }
}
