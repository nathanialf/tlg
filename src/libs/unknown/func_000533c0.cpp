/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The shape casts with a masked shape (derived names; the closest points'
 * twins are 0x57e10, 0x581c0 and 0x594a0): the core shape cast in its
 * place through the dispatcher, its mask in a copy of its side's info. */

/* The query's shape is masked. */
// NONMATCHING: the dispatcher's member is in line in the base and a call here (3.3 prices it
// 325, and takes less than 325 with the inline hint); the base's text for text (958 bytes) once
// the cast is in line.
void FUN_00053000(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, void *argument9, void *collector)
{
    hknpShapeCastQuery coreQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const hknpMaskedShape *maskedQueryShape = static_cast<const hknpMaskedShape *>(coreQuery.shape);
    queryInfo.mask = maskedQueryShape->mask;
    coreQuery.shape = maskedQueryShape->coreShape;
    context->dispatcher->FUN_00070d20(context, coreQuery, queryInfo, targetShape,
                                      targetShapeFilterData, targetInfo, queryToTarget,
                                      queryAndTargetSwapped, argument9, collector);
}

/* The target's shape is masked. */
// NONMATCHING: the dispatcher's member is in line in the base and a call here (3.3 prices it
// 325, and takes less than 325 with the inline hint); with the cast in line 926 bytes against
// 900: the base forwards one field of the query's info less.
void FUN_000533c0(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, void *argument9, void *collector)
{
    const hknpMaskedShape &maskedShape = static_cast<const hknpMaskedShape &>(targetShape);
    hknpShapeCastQuery coreQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo);
    targetInfo.mask = maskedShape.mask;
    context->dispatcher->FUN_00070d20(context, coreQuery, queryInfo, *maskedShape.coreShape,
                                      targetShapeFilterData, targetInfo, queryToTarget,
                                      queryAndTargetSwapped, argument9, collector);
}

/* Both are masked. */
// NONMATCHING: the dispatcher's member is in line in the base and a call here (3.3 prices it
// 325, and takes less than 325 with the inline hint); with the cast in line 939 bytes against
// 956: the base reads the query info's key back (0x549ad).
void FUN_00054750(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, void *argument9, void *collector)
{
    hknpShapeCastQuery coreQuery = query;
    hknpShapeQueryInfo queryInfo(queryShapeInfo, HK_NULL);
    hknpShapeQueryInfo targetInfo(targetShapeInfo, HK_NULL);
    const hknpMaskedShape *maskedQueryShape = static_cast<const hknpMaskedShape *>(coreQuery.shape);
    queryInfo.mask = maskedQueryShape->mask;
    coreQuery.shape = maskedQueryShape->coreShape;
    const hknpMaskedShape &maskedTargetShape = static_cast<const hknpMaskedShape &>(targetShape);
    targetInfo.mask = maskedTargetShape.mask;
    context->dispatcher->FUN_00070d20(context, coreQuery, queryInfo, *maskedTargetShape.coreShape,
                                      targetShapeFilterData, targetInfo, queryToTarget,
                                      queryAndTargetSwapped, argument9, collector);
}
