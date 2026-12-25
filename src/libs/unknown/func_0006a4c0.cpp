/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_welding.h"

/* A timer ended where its block ends: the buffers are given back before the
 * end is written (0x6aa8a to 0x6aad4, then 0x6aad9). derived name. */
struct ScopedTimer0006a4c0 /* derived name */
{
    explicit ScopedTimer0006a4c0(const char *name) : stream(D_16dc078)
    {
        stream->timerBegin(name);
    }

    ~ScopedTimer0006a4c0()
    {
        stream->timerEnd("Et");
    }

    ThreadBuffer *stream;
};

// NONMATCHING: 1,641 bytes of 1,641, 330 instructions of 330, 323 of them equal (round 2204X, run 2). Left: the order of
// 0x6a931 to 0x6a94e and its two registers. The base has the direction's product, the doubled cosine, the radius's pointer,
// the difference, the shift, the radius; here the doubled cosine is first and the pointer comes after the shift. The same
// products computed behind the test of the count (run 1) come in the base's order, but with the four addresses of 0x6a959
// to 0x6a968 among them.
// Round 2476X: the order of `absCos` and `radius` in the text changes nothing (run g1). Ours' block comes in the order of
// the scheduler's priority numbers (ScheduleDAGRRList.cpp 2428, 2429); the base's is level by level.
void hknpMotionWeldingModifier::FUN_0006a4c0(const ThreadContext0006a4c0 *threadContext,
                                             const ModifierSharedData *sharedData,
                                             const void *argument3,
                                             const hknpCdBodyForCollide &cdBodyA,
                                             const hknpCdBodyForCollide &cdBodyB,
                                             hknpManifold *manifolds, int numManifolds)
{
    ScopedTimer0006a4c0 timer("TtMotionWelding");
    const hknpMaterial &bodyMaterialB = threadContext->materials[cdBodyB.body->materialId.value];
    const Vec4 tolerance =
        _mm_max_ps(_mm_max_ps(_mm_set1_ps(cdBodyA.material->weldingTolerance.getReal()),
                              _mm_set1_ps(cdBodyB.material->weldingTolerance.getReal())),
                   _mm_set1_ps(bodyMaterialB.weldingTolerance.getReal()));
    LocalBuffer<Vec4> verticesA(256);
    LinearCast000a8aa0 cast;
    if (FUN_0006ab30(sharedData->solverInfo, cdBodyA, cdBodyB, tolerance, verticesA, cast)) {
        return;
    }

    FixedLocalBuffer0006a4c0<Vec4, 256> verticesB;
    hknpShapeSlot22Output leaf;
    initLeaf(leaf, reinterpret_cast<const hkTransform &>(D_14b2060[29]));
    for (int i = 0; i < numManifolds; i++) {
        hknpManifold &manifold = manifolds[i];
        const Vec4 oldMinDistance = _mm_set1_ps(manifold.minDistance);
        if (!FUN_0014a510(cdBodyA, cdBodyB, manifold, tolerance, cast, verticesB.data, leaf,
                          threadContext->pointer218)) {
            hkVector4 direction = manifold.normal;
            if (!FUN_000a8aa0(cast, manifold.collisionCache->simplex, direction.quad)) {
                Vec4 minDistance = D_14b2060[33];
                const hkVector4 normal = manifold.normal;
                const Vec4 cosAngle = _mm_dp_ps(normal.quad, direction.quad, 0x7f);
                const Vec4 correction =
                    _mm_sub_ps(normal.quad, _mm_mul_ps(direction.quad, cosAngle));
                const Vec4 radius = _mm_set1_ps(cdBodyA.leafShape->convexRadius);
                const Vec4 absCos = hkMath::quadFabs(cosAngle);
                const int numPoints = manifold.numPoints;
                for (int p = 0; p < numPoints; p += 4) {
                    Vec4 &distances4 = *reinterpret_cast<Vec4 *>(&manifold.distances[p]);
                    const Vec4 distance = _mm_add_ps(radius, distances4);
                    manifold.positions[0].quad = _mm_add_ps(
                        _mm_mul_ps(correction, broadcast<0>(distance)), manifold.positions[0].quad);
                    manifold.positions[1].quad = _mm_add_ps(
                        _mm_mul_ps(correction, broadcast<1>(distance)), manifold.positions[1].quad);
                    manifold.positions[2].quad = _mm_add_ps(
                        _mm_mul_ps(correction, broadcast<2>(distance)), manifold.positions[2].quad);
                    manifold.positions[3].quad = _mm_add_ps(
                        _mm_mul_ps(correction, broadcast<3>(distance)), manifold.positions[3].quad);
                    const Vec4 newDistance = _mm_sub_ps(_mm_mul_ps(absCos, distance), radius);
                    minDistance = _mm_min_ps(minDistance, newDistance);
                    distances4 = newDistance;
                }
                manifold.minDistance = _mm_cvtss_f32(horizontalMin<4>(minDistance));
                manifold.normal = direction;
            }
        }
        if (_mm_ucomigt_ss(oldMinDistance, _mm_mul_ps(D_14b2060[18], tolerance))) {
            manifold.byte90 = 2;
        }
    }
}
