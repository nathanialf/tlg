/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The closest points between a masked query shape and a masked target (derived name): both core
 * shapes, each mask in its shape's info, through the dispatcher. */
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
    context->dispatcher->dispatchClosestPoints(context, maskedQuery, queryInfo, coreTarget,
                                               targetShapeFilterData, targetInfo, queryToTarget,
                                               queryAndTargetSwapped, collector);
}

/* The closest points between two LOD shapes (derived name): the query's level
 * first (to 0x59a3a), then the target's (0x59a42 to 0x59a83), each at most its
 * own shape's last. */
void FUN_00059830(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector)
{
    const hknpLodShape &targetLodShape = static_cast<const hknpLodShape &>(targetShape);
    hknpClosestPointsQuery levelQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const hknpLodShape *queryLodShape = static_cast<const hknpLodShape *>(levelQuery.shape);
    const int queryLevel =
        hkMath::min2(int(levelQuery.levelOfDetail), queryLodShape->numLevelsOfDetail - 1);
    queryInfo.keyPath.appendSubKey(queryLevel, queryLodShape->numShapeKeyBits);
    levelQuery.shape = queryLodShape->shapes[queryLevel];
    const int targetLevel =
        hkMath::min2(int(query.levelOfDetail), targetLodShape.numLevelsOfDetail - 1);
    targetInfo.keyPath.appendSubKey(targetLevel, targetLodShape.numShapeKeyBits);
    context->dispatcher->dispatchClosestPoints(
        context, levelQuery, queryInfo, *targetLodShape.shapes[targetLevel], targetShapeFilterData,
        targetInfo, queryToTarget, queryAndTargetSwapped, collector);
}

/* The closest points between two scaled convex shapes (derived name): the
 * query's scale and core shape first (0x59e18 to 0x59e78), then the target's
 * (0x59e80 to 0x59ec6). */
void FUN_00059c80(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector)
{
    const hknpScaledConvexShapeBase &scaledTargetShape =
        static_cast<const hknpScaledConvexShapeBase &>(targetShape);
    hknpClosestPointsQuery coreQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const hknpScaledConvexShapeBase *scaledQueryShape =
        static_cast<const hknpScaledConvexShapeBase *>(coreQuery.shape);
    const __m128i queryClose = _mm_castps_si128(_mm_cmple_ps(
        hkMath::quadFabs(_mm_sub_ps(scaledQueryShape->scale, D_14b2060[3])), D_14b2060[35]));
    const __m128i xyz =
        _mm_castps_si128(_mm_blend_ps(_mm_setzero_ps(), _mm_castsi128_ps(_mm_set1_epi32(-1)), 7));
    if (!_mm_testc_si128(_mm_and_si128(queryClose, xyz), xyz)) {
        queryInfo.flag30 = true;
        queryInfo.shapeScale = scaledQueryShape->scale;
        queryInfo.shapeScaleOffset = scaledQueryShape->translation;
        queryInfo.unknown38 = scaledQueryShape->convexRadius;
    }
    coreQuery.shape = scaledQueryShape->coreShape;
    const __m128i targetClose = _mm_castps_si128(_mm_cmple_ps(
        hkMath::quadFabs(_mm_sub_ps(scaledTargetShape.scale, D_14b2060[3])), D_14b2060[35]));
    if (!_mm_testc_si128(_mm_and_si128(targetClose, xyz), xyz)) {
        targetInfo.flag30 = true;
        targetInfo.shapeScale = scaledTargetShape.scale;
        targetInfo.shapeScaleOffset = scaledTargetShape.translation;
        targetInfo.unknown38 = scaledTargetShape.convexRadius;
    }
    const hknpShape &coreTarget = *scaledTargetShape.coreShape;
    context->dispatcher->dispatchClosestPoints(context, coreQuery, queryInfo, coreTarget,
                                               targetShapeFilterData, targetInfo, queryToTarget,
                                               queryAndTargetSwapped, collector);
}
