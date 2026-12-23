/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include <smmintrin.h>

#include "tlg_lib_motionwelding.h"

/* The cast of the first body against the second set up (0x6ab30): not zero
 * where the bodies do not move enough for it. derived name. */
int FUN_0006ab30(const hknpSolverInfo *solverInfo, const hknpCdBodyForCollide &cdBodyA,
                 const hknpCdBodyForCollide &cdBodyB, const Vec4 &tolerance,
                 LocalBuffer<Vec4> &verticesA, LinearCast000a8aa0 &cast);

/* The cast completed for one manifold (0x14a510): zero where it is to be
 * made, else the test that ruled it out. derived name. */
int FUN_0014a510(const hknpCdBodyForCollide &cdBodyA, const hknpCdBodyForCollide &cdBodyB,
                 const hknpManifold &manifold, const Vec4 &tolerance, LinearCast000a8aa0 &cast,
                 Vec4 *verticesB, hknpShapeSlot22Output &leaf, void *pointer218);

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

/* Room for N elements from the thread's stack allocator, the number in the
 * type. derived name. */
template <typename T, int N>
struct FixedLocalBuffer0006a4c0 /* derived name */
{
    FixedLocalBuffer0006a4c0() : data(stackAllocate<T>(N)) {}

    ~FixedLocalBuffer0006a4c0()
    {
        Allocator0000ed40 &stack = D_16dc070->stack;
        const int numBytes = LocalBuffer<T>::roundedSize(N);
        /* Loaded before its compare (0x6aa56; 0x6a426, 0x75da0, 0x14afba,
         * 0x14c81c, 0x14cad4 and 0x14cb1e the same), D171. */
        const int slabSize = stack.slabSize;
        if (slabSize >= numBytes && reinterpret_cast<char *>(data) + numBytes == stack.cur &&
            stack.slabStart != reinterpret_cast<char *>(data)) {
            stack.cur = reinterpret_cast<char *>(data);
        } else {
            stack.FUN_0000f460(data, numBytes);
        }
    }

    T *data;
};

static inline bool allXYZ(const Vec4 &comparison) /* derived name */
{
    const __m128 xyz = _mm_blend_ps(_mm_setzero_ps(), _mm_castsi128_ps(_mm_set1_epi32(-1)), 7);
    return _mm_testc_si128(_mm_castps_si128(_mm_and_ps(comparison, xyz)), _mm_castps_si128(xyz));
}

/* A leaf query's record made empty under a transform: the transform's state
 * found from it, then no quad's flags and no shape tag (0x6a688 to 0x6a820).
 * derived name. */
static inline void initLeaf(hknpShapeSlot22Output &leaf, const hkTransform &transform)
{
    leaf.shape = HK_NULL;
    leaf.leafShape = HK_NULL;
    leaf.transform = transform;
    leaf.scale = D_14b2060[3];
    leaf.numLevels = 0;
    leaf.flags = 1 << 3;
    leaf.value = 0;
    const Vec4 epsilon = D_14b2060[35];
    if (FUN_0001add0(transform.rotation, identityRotation(), epsilon)) {
        leaf.flags |= hknpShapeSlot22Output::TRANSFORM_IS_TRANSLATION;
        if (allXYZ(_mm_cmple_ps(hkMath::quadFabs(_mm_sub_ps(transform.translation, D_14b2060[2])),
                                D_14b2060[35]))) {
            leaf.flags |= hknpShapeSlot22Output::TRANSFORM_IS_IDENTITY;
        }
    }
    for (int i = 0; i < 10; i++) {
        leaf.quadShapeTags[i] = 0xffff;
        leaf.quadFlags[i] = 0;
    }
}

// NONMATCHING: 1,641 bytes of 1,641, 330 instructions of 330, 310 of them equal, every relocation in its place. Left: the
// order instruction selection gives at two places, and the vector registers from 0x6a931 to the end of the inner loop.
// Before the loop (0x6a937 to 0x6a94e) the base has the direction's product, the doubled cosine, the two loads, the
// difference, the shift; here the doubled cosine is first and the loads are last. In the loop the counter is incremented
// before the last product there (0x6a9bc, 0x6a9bf), after it here.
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
                Vec4 *distances = reinterpret_cast<Vec4 *>(manifold.distances);
                for (int p = 0, block = 0; p < numPoints; p += 4, block++) {
                    Vec4 &distances4 = distances[block];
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
