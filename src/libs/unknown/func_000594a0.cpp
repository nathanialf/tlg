/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The closest points between a masked query shape and a masked target (derived name): both core
 * shapes, each mask in its shape's info, through the dispatcher. */
// NONMATCHING: the dispatcher's member is in line in the base and a call here (3.3 prices it
// 325, and takes less than 325 with the inline hint); with the dispatch in line 902 bytes
// against 911: the base reads the query info's key back (0x596e6).
void FUN_000594a0(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector)
{
    const hknpMaskedShape &maskedTarget = static_cast<const hknpMaskedShape &>(targetShape);
    hknpClosestPointsQuery maskedQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const hknpMaskedShape *maskedQueryShape =
        static_cast<const hknpMaskedShape *>(maskedQuery.shape);
    queryInfo.mask = maskedQueryShape->mask;
    maskedQuery.shape = maskedQueryShape->coreShape;
    targetInfo.mask = maskedTarget.mask;
    const hknpShape &coreTarget = *maskedTarget.coreShape;
    context->dispatcher->FUN_00070ae0(context, maskedQuery, queryInfo, coreTarget,
                                      targetShapeFilterData, targetInfo, queryToTarget,
                                      queryAndTargetSwapped, collector);
}
