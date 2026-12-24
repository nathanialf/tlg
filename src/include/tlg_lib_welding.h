#pragma once

#include <smmintrin.h>

#include "tlg_lib_motionwelding.h"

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

/* The cast of the first body against the second set up (0x6ab30, called at
 * 0x6a330 and by the motion welding): one where the bodies do not move
 * enough for it, else zero. derived name. */
int FUN_0006ab30(const hknpSolverInfo *solverInfo, const hknpCdBodyForCollide &cdBodyA,
                 const hknpCdBodyForCollide &cdBodyB, const Vec4 &tolerance,
                 LocalBuffer<Vec4> &verticesA, LinearCast000a8aa0 &cast);

/* The cast completed for one manifold (0x14a510): zero where it is to be
 * made, else the test that ruled it out. derived name. */
int FUN_0014a510(const hknpCdBodyForCollide &cdBodyA, const hknpCdBodyForCollide &cdBodyB,
                 const hknpManifold &manifold, const Vec4 &tolerance, LinearCast000a8aa0 &cast,
                 Vec4 *verticesB, hknpShapeSlot22Output &leaf, void *pointer218);
