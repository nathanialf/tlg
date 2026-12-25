/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The ray cast's context with a query context of its own over a triangle
 * it holds, no dispatcher (0x143e90: the context's query, ray and
 * collector stored before the triangle is built, the query context and the
 * rest after it). derived name. */
struct OwnQueryContext00143e90 : public RayCastContext00144a60 /* derived name */
{
    OwnQueryContext00143e90(const hknpRayCastQuery &query_, const hkcdRay *ray_,
                            const hknpBody *bodies_, hknpCollisionQueryCollector *collector_)
        : RayCastContext00144a60(query_, ray_, bodies_, collector_), triangle(0.0f),
          ownContext(HK_NULL, reinterpret_cast<hknpTriangleShape *>(triangle.buffer))
    {
        queryContext = &ownContext;
        setUp(query_, collector_);
    }

    InplaceTriangle00078160 triangle;
    hknpCollisionQueryContext ownContext;
};

void BroadPhaseLayers00142a40::FUN_00143e90(const hknpRayCastQuery &query, const hknpBody *bodies,
                                            const hknpWorld *world, const hkIntSpaceUtil &intSpace,
                                            hknpCollisionQueryCollector *collector) const
{
    /* The ray in the broad phase's 16-bit space (the offset first: the
     * query's origin is the add's folded operand, 0x143ee9). */
    const Vec4 origin =
        _mm_mul_ps(_mm_add_ps(intSpace.bitOffsetLow, query.ray.origin), intSpace.bitScale);
    const Vec4 direction = _mm_mul_ps(intSpace.bitScale, query.ray.direction);
    hkcdRay ray;
    ray.setOriginDirection(origin, direction);
    OwnQueryContext00143e90 context(query, &ray, bodies, collector);
    context.ownContext.shapeTagCodec = reinterpret_cast<const hknpShapeTagCodec *>(
        static_cast<hknpWorldObject6c0 *>(world->object6b8));
    for (u8 layer = 0; layer < numLayers; layer++) {
        if (!query.filter || query.filter->FUN_00167ad0(1, layer)) {
            const BroadPhaseTree00142a40 *tree = trees[layer];
            FUN_00144170(tree, tree->root, &query, &ray, &context, collector);
        }
    }
}
