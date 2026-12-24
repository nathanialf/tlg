/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

// NONMATCHING: the dispatcher's member is in line in the base and a call here (3.3 prices it
// 325, and takes less than 325 with the inline hint); with the dispatch in line the base's size
// (868 bytes), the core shape read (0x58349) one place early.
void FUN_000581c0(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector)
{
    const hknpMaskedShape &maskedShape = static_cast<const hknpMaskedShape &>(targetShape);
    hknpClosestPointsQuery maskedQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo);
    targetInfo.mask = maskedShape.mask;
    context->dispatcher->FUN_00070ae0(context, maskedQuery, queryInfo, *maskedShape.coreShape,
                                      targetShapeFilterData, targetInfo, queryToTarget,
                                      queryAndTargetSwapped, collector);
}
