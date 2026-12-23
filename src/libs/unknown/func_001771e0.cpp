/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The pointer to a body's element of a property map's field, none when
 * the body has none (derived name). */
static inline void *const *bodyProperty(const BitFieldMap00199770 &map, hkUlong bodyIndex,
                                        u16 key) /* derived name */
{
    const BitFieldMap00199770::Block *block =
        map.fields.FUN_00199520<BitFieldMap00199770::Block *>(key, 0);
    if (block && u32(block->bits.storage.numBits) > u32(bodyIndex) &&
        block->bits.get(int(bodyIndex))) {
        return &block->elements[u32(bodyIndex)];
    }
    return HK_NULL;
}

// NONMATCHING: 109 of 111 (docs/NOTES.md, Round 826S): the property's index taken as an hkUlong
// (the sign-extended id; its element index `and`ed to 32 bits, as the base's `mov ecx, ebx`) leaves
// no zext of the id's load for CodeGenPrepare to move, so the world's load comes first as in the
// base; left: list-ilp places the bodies' array load (`mov rax, [r15+0x20]`) before the id's
// `movsxd rbx` (0x17735a), the base after it (0x17735e). Counted by hand, not traced: the two loads
// are one step apart in depth and two in height, inside list-ilp's window of 6
// (ScheduleDAGRRList.cpp:97, 2647, 2657); of the later keys the nearest use (:2460) gives our
// order, as the id's `lea` stands higher than the bodies' `test`. The base's order needs an earlier
// key to prefer the bodies' load: which property of the source sets it is not found.
void hknpCharacterProxy::FUN_001771e0(const hknpCharacterProxyContact &contact,
                                      const hknpMaterial *material, Elements000760c0 *sink)
{
    const float distance = lane(contact.contactPoint.separatingNormal, 3);
    hknpManifold manifold;
    manifold.init();
    manifold.numPoints = 1;
    for (int i = 0; i < 4; i++) {
        manifold.distances[i] = distance;
    }
    manifold.minDistance = distance;
    for (int i = 0; i < 4; i++) {
        manifold.positions[i].quad = contact.contactPoint.position;
    }
    manifold.normal.quad = contact.contactPoint.separatingNormal;
    manifold.material = material;

    ContactParams001771e0 params;
    params.restitution = contact.flag28 == 1 ? 0.0f : 1.0f;
    Pair08Owner *record = HK_NULL;
    sink->FUN_000769c0(bodyId.value, contact.bodyId.value, &manifold, material, material, &params,
                       &record);

    const hknpWorld *const proxyWorld = world;
    const int bodyIndex = contact.bodyId.value;
    if (proxyWorld->bodyManager.bodies[bodyIndex].flags & 2) {
        const float share = contactShare;
        Pair08Owner *const contactRecord = record;
        if (!bodyProperty(proxyWorld->bodyManager.fieldMap, bodyIndex, 0xf002)) {
            FUN_00034970(contactRecord, 3, share * _mm_cvtss_f32(proxyWorld->solverInfo.vector20));
        }
    }
}
