/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

void hknpCollisionQueryDispatcher::FUN_00070ae0(
    hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryInfo, const hknpShape &targetShape,
    const hknpQueryFilterData &targetFilterData, const hknpShapeQueryInfo &targetInfo,
    const hkTransform &queryToTarget, bool flipped, hknpCollisionQueryCollector *collector) const
{
    context->dispatcher = this;
    dispatchClosestPoints(context, query, queryInfo, targetShape, targetFilterData, targetInfo,
                          queryToTarget, flipped, collector);
}

void hknpCollisionQueryDispatcher::FUN_00070d20(
    hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
    const hknpShapeQueryInfo &queryInfo, const hknpShape &targetShape,
    const hknpQueryFilterData &targetFilterData, const hknpShapeQueryInfo &targetInfo,
    const hkTransform &queryToTarget, bool flipped, hknpCollisionQueryCollector *hitCollector,
    hknpCollisionQueryCollector *startPointCollector) const
{
    context->dispatcher = this;
    dispatchShapeCast(context, query, queryInfo, targetShape, targetFilterData, targetInfo,
                      queryToTarget, flipped, hitCollector, startPointCollector);
}
