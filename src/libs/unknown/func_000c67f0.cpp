/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include <smmintrin.h>

#include "tlg_hk_reflect.h"

void SupportPair000c67f0::FUN_000c67f0(const hknpShape *shapeA, const Vec4 &directionA,
                                       const hknpShape *shapeB, const hkTransform &aTb,
                                       Vec4 *vertexAinAOut, Vec4 *vertexBinBOut,
                                       Vec4 *vertexBinAOut) const
{
    shapeA->unknownVirtual11(directionA, vertexAinAOut);

    const Vec4 negated = _mm_xor_ps(directionA, _mm_set1_ps(-0.0f));
    const Vec4 directionB = _mm_or_ps(_mm_or_ps(_mm_dp_ps(negated, aTb.rotation.col0, 0x71),
                                                _mm_dp_ps(negated, aTb.rotation.col1, 0x72)),
                                      _mm_dp_ps(negated, aTb.rotation.col2, 0x74));
    shapeB->unknownVirtual11(directionB, vertexBinBOut);

    const Vec4 b = *vertexBinBOut;
    const Vec4 x = _mm_shuffle_ps(b, b, _MM_SHUFFLE(0, 0, 0, 0));
    const Vec4 y = _mm_shuffle_ps(b, b, _MM_SHUFFLE(1, 1, 1, 1));
    const Vec4 z = _mm_shuffle_ps(b, b, _MM_SHUFFLE(2, 2, 2, 2));
    const Vec4 xy = _mm_add_ps(_mm_mul_ps(x, aTb.rotation.col0), _mm_mul_ps(y, aTb.rotation.col1));
    const Vec4 position =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(z, aTb.rotation.col2), xy), aTb.translation);
    *vertexBinAOut = _mm_blend_ps(position, b, 8);
}
