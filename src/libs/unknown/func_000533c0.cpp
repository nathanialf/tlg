/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The shape casts with a masked, a LOD or a scaled convex shape on either side
 * or on both (derived names; the closest points' twins stand from 0x57e10 to
 * 0x59c80): the shape inside is cast in its place through the dispatcher, and
 * a copy of its side's info takes what the outer shape adds: the mask, the
 * level's part of the key, or the scale. */

/* The query's shape is masked. */
void FUN_00053000(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector)
{
    hknpShapeCastQuery coreQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const hknpMaskedShape *maskedQueryShape = static_cast<const hknpMaskedShape *>(coreQuery.shape);
    queryInfo.mask = maskedQueryShape->mask;
    coreQuery.shape = maskedQueryShape->coreShape;
    context->dispatcher->dispatchShapeCast(
        context, coreQuery, queryInfo, targetShape, targetShapeFilterData, targetInfo,
        queryToTarget, queryAndTargetSwapped, hitCollector, startPointCollector);
}

/* The target's shape is masked. The core shape is read in a statement of its
 * own ahead of the call: INFERRED from the two loads' order in the base, the
 * dispatcher's first (0x53555, 0x5355e). */
void FUN_000533c0(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector)
{
    const hknpMaskedShape &maskedShape = static_cast<const hknpMaskedShape &>(targetShape);
    hknpShapeCastQuery coreQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo);
    targetInfo.mask = maskedShape.mask;
    const hknpShape &coreTarget = *maskedShape.coreShape;
    context->dispatcher->dispatchShapeCast(
        context, coreQuery, queryInfo, coreTarget, targetShapeFilterData, targetInfo, queryToTarget,
        queryAndTargetSwapped, hitCollector, startPointCollector);
}

/* The query's shape is a LOD shape: the level the query asks for, at most the
 * last (0x53903 to 0x5391e), in a copy of the query (0x53954), the query
 * info's key extended by the level (0x538f2 to 0x53942) and no key mask. */
void FUN_00053750(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector)
{
    hknpShapeCastQuery levelQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const hknpLodShape *lodShape = static_cast<const hknpLodShape *>(levelQuery.shape);
    const int level = hkMath::min2(int(levelQuery.levelOfDetail), lodShape->numLevelsOfDetail - 1);
    queryInfo.keyPath.appendSubKey(level, lodShape->numShapeKeyBits);
    levelQuery.shape = lodShape->shapes[level];
    context->dispatcher->dispatchShapeCast(
        context, levelQuery, queryInfo, targetShape, targetShapeFilterData, targetInfo,
        queryToTarget, queryAndTargetSwapped, hitCollector, startPointCollector);
}

/* The target's shape is a LOD shape: the level the query asks for, at most
 * the last (0x53d21 to 0x53d38), in the target's place (0x53d52), the target
 * info's key extended by the level (0x53d18 to 0x53d4b) and no key mask. */
void FUN_00053b60(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector)
{
    const hknpLodShape &lodShape = static_cast<const hknpLodShape &>(targetShape);
    hknpShapeCastQuery levelQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const int level = hkMath::min2(int(query.levelOfDetail), lodShape.numLevelsOfDetail - 1);
    targetInfo.keyPath.appendSubKey(level, lodShape.numShapeKeyBits);
    context->dispatcher->dispatchShapeCast(
        context, levelQuery, queryInfo, *lodShape.shapes[level], targetShapeFilterData, targetInfo,
        queryToTarget, queryAndTargetSwapped, hitCollector, startPointCollector);
}

/* The query's shape is a scaled convex shape: its core shape in a copy of the
 * query (0x5416e); a scale that is not one in every direction (0x54111 to
 * 0x54136) goes with its translation and the shape's convex radius into the
 * query's info (0x54138 to 0x54161). */
void FUN_00053f60(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector)
{
    hknpShapeCastQuery coreQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const hknpScaledConvexShapeBase *scaledShape =
        static_cast<const hknpScaledConvexShapeBase *>(coreQuery.shape);
    const __m128i close = _mm_castps_si128(_mm_cmple_ps(
        hkMath::quadFabs(_mm_sub_ps(scaledShape->scale, D_14b2060[3])), D_14b2060[35]));
    const __m128i xyz =
        _mm_castps_si128(_mm_blend_ps(_mm_setzero_ps(), _mm_castsi128_ps(_mm_set1_epi32(-1)), 7));
    if (!_mm_testc_si128(_mm_and_si128(close, xyz), xyz)) {
        queryInfo.flag30 = true;
        queryInfo.shapeScale = scaledShape->scale;
        queryInfo.shapeScaleOffset = scaledShape->translation;
        queryInfo.unknown38 = scaledShape->convexRadius;
    }
    coreQuery.shape = scaledShape->coreShape;
    context->dispatcher->dispatchShapeCast(
        context, coreQuery, queryInfo, targetShape, targetShapeFilterData, targetInfo,
        queryToTarget, queryAndTargetSwapped, hitCollector, startPointCollector);
}

/* The target's shape is a scaled convex shape: its core shape in the target's
 * place (0x54562); a scale that is not one in every direction (0x54514 to
 * 0x54539) goes with its translation and the shape's convex radius into the
 * target's info (0x5453b to 0x54559). */
void FUN_00054370(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector)
{
    const hknpScaledConvexShapeBase &scaledShape =
        static_cast<const hknpScaledConvexShapeBase &>(targetShape);
    hknpShapeCastQuery coreQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const __m128i close = _mm_castps_si128(
        _mm_cmple_ps(hkMath::quadFabs(_mm_sub_ps(scaledShape.scale, D_14b2060[3])), D_14b2060[35]));
    const __m128i xyz =
        _mm_castps_si128(_mm_blend_ps(_mm_setzero_ps(), _mm_castsi128_ps(_mm_set1_epi32(-1)), 7));
    if (!_mm_testc_si128(_mm_and_si128(close, xyz), xyz)) {
        targetInfo.flag30 = true;
        targetInfo.shapeScale = scaledShape.scale;
        targetInfo.shapeScaleOffset = scaledShape.translation;
        targetInfo.unknown38 = scaledShape.convexRadius;
    }
    const hknpShape &coreTarget = *scaledShape.coreShape;
    context->dispatcher->dispatchShapeCast(
        context, coreQuery, queryInfo, coreTarget, targetShapeFilterData, targetInfo, queryToTarget,
        queryAndTargetSwapped, hitCollector, startPointCollector);
}

/* Both are masked. */
void FUN_00054750(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector)
{
    hknpShapeCastQuery coreQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const hknpMaskedShape *maskedQueryShape = static_cast<const hknpMaskedShape *>(coreQuery.shape);
    queryInfo.mask = maskedQueryShape->mask;
    coreQuery.shape = maskedQueryShape->coreShape;
    const hknpMaskedShape &maskedTargetShape = static_cast<const hknpMaskedShape &>(targetShape);
    targetInfo.mask = maskedTargetShape.mask;
    const hknpShape &coreTarget = *maskedTargetShape.coreShape;
    context->dispatcher->dispatchShapeCast(
        context, coreQuery, queryInfo, coreTarget, targetShapeFilterData, targetInfo, queryToTarget,
        queryAndTargetSwapped, hitCollector, startPointCollector);
}

/* Both are LOD shapes: the query's level first (0x54cbd to 0x54d2f), then the
 * target's (0x54d37 to 0x54d78), each at most its own shape's last. */
void FUN_00054b10(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector)
{
    const hknpLodShape &targetLodShape = static_cast<const hknpLodShape &>(targetShape);
    hknpShapeCastQuery levelQuery = query;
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
    context->dispatcher->dispatchShapeCast(
        context, levelQuery, queryInfo, *targetLodShape.shapes[targetLevel], targetShapeFilterData,
        targetInfo, queryToTarget, queryAndTargetSwapped, hitCollector, startPointCollector);
}

/* Both are scaled convex shapes: the query's scale and core shape first
 * (0x5514b to 0x551a3), then the target's (0x551ab to 0x551f4). The
 * lanes' mask is one integer vector: INFERRED from the place of the copy's
 * last two loads, ahead of its stores (0x54fc5, 0x54fc9), which a mask used
 * as two types does not give. */
void FUN_00054f90(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector)
{
    const hknpScaledConvexShapeBase &scaledTargetShape =
        static_cast<const hknpScaledConvexShapeBase &>(targetShape);
    hknpShapeCastQuery coreQuery = query;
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
    context->dispatcher->dispatchShapeCast(
        context, coreQuery, queryInfo, coreTarget, targetShapeFilterData, targetInfo, queryToTarget,
        queryAndTargetSwapped, hitCollector, startPointCollector);
}
