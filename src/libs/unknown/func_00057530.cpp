/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* derived name: a compound query shape's closest points against the target,
 * an instance at a time: the instance's transform, its translation under the
 * query's own scale, its scale with the query's (and, for a convex shape, the
 * offset and radius that scale gives it), the instance's index appended to
 * the query's path, its filter data decoded from its shape tag when the
 * context has a codec, then the pair dispatched. */
void FUN_00057530(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector)
{
    const hknpCompoundShape *compoundShape = static_cast<const hknpCompoundShape *>(query.shape);
    for (int i = compoundShape->instances.getNextUsed(-1); i != -1;
         i = compoundShape->instances.getNextUsed(i)) {
        hknpShapeInstanceId instanceId;
        instanceId.value = short(i);
        const hknpShapeInstance &instance = compoundShape->instances[instanceId];
        hknpShapeQueryInfo instanceInfo(queryShapeInfo, HK_NULL);
        /* The scale and the flags read ahead of the transform's copy
         * (0x5765a, 0x57655; its first store 0x57667). */
        Vec4 instanceScale = instance.scale.quad;
        const int instanceFlags = instance.getFlags();
        hkTransform instanceTransform;
        instanceTransform = instance.transform;
        if (queryShapeInfo.flag30) {
            instanceTransform.translation =
                _mm_mul_ps(instanceTransform.translation, queryShapeInfo.shapeScale);
            instanceScale = _mm_mul_ps(instanceScale, queryShapeInfo.shapeScale);
        }
        if (queryShapeInfo.flag30 || (instanceFlags & hknpShapeInstance::HAS_SCALE)) {
            instanceInfo.flag30 = true;
            instanceInfo.shapeScale = instanceScale;
            instanceInfo.shapeScaleOffset = _mm_setzero_ps();
            /* The instance's own mode where it has a scale, else the query's
             * (0x576e2 to 0x576f7), kept over the shape's call (0x57747). */
            int scaleMode = queryShapeInfo.unknown34;
            if (instance.getFlags() & hknpShapeInstance::HAS_SCALE) {
                scaleMode = !(instance.getFlags() & hknpShapeInstance::SCALE_SURFACE);
            }
            instanceInfo.unknown34 = scaleMode;
            const hknpShape *shape = instance.shape;
            instanceInfo.unknown38 = shape->convexRadius;
            if (shape->flags & hknpShape::IS_CONVEX_SHAPE) {
                const hknpConvexShape *convex = static_cast<const hknpConvexShape *>(shape);
                FUN_00169c90(convex->unknownVirtual5(), convex->vertices.beginBytes(),
                             convex->vertices.getSize(), scaleMode, instanceInfo.shapeScale,
                             instanceInfo.unknown38, instanceInfo.shapeScaleOffset);
            }
        }
        hkTransform instanceToTarget;
        instanceToTarget.FUN_00010b40(queryToTarget, instanceTransform);
        hkTransform instanceToWorld;
        instanceToWorld.setMul(*queryShapeInfo.shapeToWorld, instanceTransform);
        /* Read ahead of the key's store (0x57896, 0x57899). */
        const hknpShape *instanceShape = instance.shape;
        instanceInfo.keyPath.appendSubKey(instanceId.value, compoundShape->numShapeKeyBits);
        instanceInfo.shapeToWorld = &instanceToWorld;
        hknpClosestPointsQuery instanceQuery = query;
        instanceQuery.shape = instanceShape;
        if (context->shapeTagCodec) {
            context->shapeTagCodec->unknownVirtual6(
                instance.shapeTag, 4, queryShapeInfo.body, queryShapeInfo.unknown8, compoundShape,
                instanceInfo.keyPath.key, instanceShape, &instanceQuery.filterData);
        }
        context->dispatcher->FUN_00070ae0(context, instanceQuery, instanceInfo, targetShape,
                                          targetShapeFilterData, targetShapeInfo, instanceToTarget,
                                          queryAndTargetSwapped, collector);
    }
}
