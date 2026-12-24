/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The closest points to a masked target (derived name). The core shape is
 * read in a statement of its own ahead of the call: INFERRED from the two
 * loads' order in the base, the dispatcher's first (0x58340, 0x58349). */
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
    const hknpShape &coreTarget = *maskedShape.coreShape;
    context->dispatcher->dispatchClosestPoints(context, maskedQuery, queryInfo, coreTarget,
                                               targetShapeFilterData, targetInfo, queryToTarget,
                                               queryAndTargetSwapped, collector);
}

/* The closest points from a LOD query shape (derived name): the level the
 * query asks for, at most the last (0x586ce to 0x586e9), in a copy of the
 * query (0x5871f), the query info's key extended by the level (0x586bd to
 * 0x5870d) and no key mask. */
void FUN_00058530(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector)
{
    hknpClosestPointsQuery levelQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const hknpLodShape *lodShape = static_cast<const hknpLodShape *>(levelQuery.shape);
    const int level = hkMath::min2(int(levelQuery.levelOfDetail), lodShape->numLevelsOfDetail - 1);
    queryInfo.keyPath.appendSubKey(level, lodShape->numShapeKeyBits);
    levelQuery.shape = lodShape->shapes[level];
    context->dispatcher->dispatchClosestPoints(context, levelQuery, queryInfo, targetShape,
                                               targetShapeFilterData, targetInfo, queryToTarget,
                                               queryAndTargetSwapped, collector);
}

/* The closest points to a LOD target (derived name): the level the query asks
 * for, at most the last (0x58acc to 0x58ade), in the target's place, the
 * target info's key extended by the level and no key mask, as the LOD shape's
 * own slots hand a query on (0x68810). */
void FUN_00058920(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector)
{
    const hknpLodShape &lodShape = static_cast<const hknpLodShape &>(targetShape);
    hknpClosestPointsQuery levelQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const int level = hkMath::min2(int(query.levelOfDetail), lodShape.numLevelsOfDetail - 1);
    targetInfo.keyPath.appendSubKey(level, lodShape.numShapeKeyBits);
    context->dispatcher->dispatchClosestPoints(
        context, levelQuery, queryInfo, *lodShape.shapes[level], targetShapeFilterData, targetInfo,
        queryToTarget, queryAndTargetSwapped, collector);
}

/* The closest points from a scaled convex query shape (derived name): its
 * core shape in a copy of the query; a scale that is not one in every
 * direction (0x58e96 to 0x58ebb) goes with its translation and the shape's
 * convex radius into the query's info. */
void FUN_00058d00(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector)
{
    hknpClosestPointsQuery coreQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const hknpScaledConvexShapeBase *scaledShape =
        static_cast<const hknpScaledConvexShapeBase *>(coreQuery.shape);
    const __m128 xyz = _mm_blend_ps(_mm_setzero_ps(), _mm_castsi128_ps(_mm_set1_epi32(-1)), 7);
    const Vec4 difference = hkMath::quadFabs(_mm_sub_ps(scaledShape->scale, D_14b2060[3]));
    if (!_mm_testc_si128(_mm_castps_si128(_mm_and_ps(_mm_cmple_ps(difference, D_14b2060[35]), xyz)),
                         _mm_castps_si128(xyz))) {
        queryInfo.flag30 = true;
        queryInfo.shapeScale = scaledShape->scale;
        queryInfo.shapeScaleOffset = scaledShape->translation;
        queryInfo.unknown38 = scaledShape->convexRadius;
    }
    coreQuery.shape = scaledShape->coreShape;
    context->dispatcher->dispatchClosestPoints(context, coreQuery, queryInfo, targetShape,
                                               targetShapeFilterData, targetInfo, queryToTarget,
                                               queryAndTargetSwapped, collector);
}

/* The closest points to a scaled convex target (derived name): its core shape
 * in the target's place (0x592b4); a scale that is not one in every direction
 * (0x59269 to 0x5928e) goes with its translation and the shape's convex radius
 * into the target's info (0x59290 to 0x592ab). */
void FUN_000590e0(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector)
{
    const hknpScaledConvexShapeBase &scaledShape =
        static_cast<const hknpScaledConvexShapeBase &>(targetShape);
    hknpClosestPointsQuery coreQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const __m128 xyz = _mm_blend_ps(_mm_setzero_ps(), _mm_castsi128_ps(_mm_set1_epi32(-1)), 7);
    const Vec4 difference = hkMath::quadFabs(_mm_sub_ps(scaledShape.scale, D_14b2060[3]));
    if (!_mm_testc_si128(_mm_castps_si128(_mm_and_ps(_mm_cmple_ps(difference, D_14b2060[35]), xyz)),
                         _mm_castps_si128(xyz))) {
        targetInfo.flag30 = true;
        targetInfo.shapeScale = scaledShape.scale;
        targetInfo.shapeScaleOffset = scaledShape.translation;
        targetInfo.unknown38 = scaledShape.convexRadius;
    }
    const hknpShape &coreTarget = *scaledShape.coreShape;
    context->dispatcher->dispatchClosestPoints(context, coreQuery, queryInfo, coreTarget,
                                               targetShapeFilterData, targetInfo, queryToTarget,
                                               queryAndTargetSwapped, collector);
}
