/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

/* derived name: a new pair of composite shapes' cache appended to the
 * writer (the dispatcher's creator for that pair): cleared, its header, its
 * aabb emptied (0x14a1f0, out of line), its range emptied; the bodies
 * ordered, the composite one first, the one with more key bits first when
 * both are composite (types 7 and 8), the keyframed or static one second;
 * the flags of the pair's qualities as the convex and composite pair's. */
// NONMATCHING: 396 bytes against 399, one class left. With the two composite tests joined by
// `&` the shared block that tests the first body's type again is kept (JumpThreading cannot read
// the first type from an `and` edge) and every register is the base's; but InstCombine's
// FoldAndOfICmps folds (a - 7 < 2) & (b - 7 < 2) to ((a - 7) | (b - 7)) < 2, one compare, where
// the base's isel split an i1 and/or into two compares (`ja` to the shared block, `jbe` to the key
// bits). The base's IR had an i1 `or` of the not-composite tests (ugt 1, which FoldOrOfICmps
// keeps) at isel; `!a | !b` on bools stays an i32 `or` of zexts (not split, 405 bytes), and `&&`
// or `||` leave branches FoldBranchToCommonDest cannot join (the second test's add is a bonus
// instruction whose operand the first test does not use) so JumpThreading threads both edges
// (NOTES "Round 826S").
void FUN_00199970(const hknpWorld *world, const hknpBody *bodyA, const hknpBody *bodyB,
                  hkBlockStreamWriter *writer)
{
    CompositeCompositeCache00199970 *cache = static_cast<CompositeCompositeCache00199970 *>(
        writer->reserve(sizeof(CompositeCompositeCache00199970)));
    hkString::memSet16(cache, &D_14b2060[2], sizeof(*cache) / 16);
    const CollisionCache001785a0::Header header = {5, sizeof(*cache) / 16};
    cache->header = header;
    memset(&cache->unknownA, 0, 6);
    cache->aabb.FUN_0014a1f0();
    cache->unknown14 = 0;
    cache->unknown10 = 0;
    cache->childCacheRange.startBlock = HK_NULL;
    cache->childCacheRange.numElements = 0;
    cache->unknown18 = 0;

    bool swap;
    if ((bodyA->flags & 1) && (bodyB->flags & 2)) {
        swap = true;
    } else if ((bodyA->flags & 2) && (bodyB->flags & 2)) {
        const hknpShape *shapeA = bodyA->shape;
        const hknpShape *shapeB = bodyB->shape;
        const int typeA = shapeA->unknownVirtual5();
        const int typeB = shapeB->unknownVirtual5();
        const bool compositeA = u32(typeA - 7) <= 1;
        const bool compositeB = u32(typeB - 7) <= 1;
        if (compositeA & compositeB) {
            swap = shapeA->numShapeKeyBits <= shapeB->numShapeKeyBits;
        } else {
            swap = !compositeA;
        }
    } else {
        swap = false;
    }
    if (swap) {
        cache->bodyIdA = bodyB->id;
        cache->bodyIdB = bodyA->id;
    } else {
        cache->bodyIdA = bodyA->id;
        cache->bodyIdB = bodyB->id;
    }

    const hknpBodyQuality &qualityA = world->qualityLibrary->qualities[bodyA->qualityId];
    const hknpBodyQuality &qualityB = world->qualityLibrary->qualities[bodyB->qualityId];
    u32 qualityFlags;
    if (qualityA.priority < qualityB.priority) {
        qualityFlags = qualityA.supportedFlags & qualityB.requestedFlags;
    } else {
        qualityFlags = qualityB.supportedFlags & qualityA.requestedFlags;
    }
    cache->unknownC = u16(qualityFlags);
    writer->advance(sizeof(CompositeCompositeCache00199970));
}
