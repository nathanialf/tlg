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

// NONMATCHING: 109 of 111 instructions, 549 bytes as the base: the bodies' array load
// (`mov rax, [r15+0x20]`, 0x17735e in the base) stands ahead of the id's `movsxd rbx` (0x17735a) here.
// Round 2196X, read in a print of every pass: the id leaves its block as ONE value, the sign-extended
// one; the later blocks' 32-bit uses are truncations of it (CodeGenPrepare's OptimizeExtUses). Bottom up,
// list-ilp (ScheduleDAGRRList.cpp, ilp_ls_rr_sort) has both loads ready behind the `lea`, all keys equal
// up to BURRSort's nearest use, which takes the id's load first (counted by hand). In the base's order
// the bodies' load is taken first. Round 2478X: the id is read twice by the source (the argument at
// 0x177322, the local at 0x17735a, the call 0x177353 between them); the base's order needs a chain from
// the id's load to the bodies' load, not one more user of the id; the source that gives it is not
// found. With the property's index a 32-bit value (Round 826S) CodeGenPrepare moves
// its zext to the id's load and the world's load no longer comes first.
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
