/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include <smmintrin.h>

#include "tlg_hk_reflect.h"

/* A half's value in all four lanes: its sixteen bits are the float's upper
 * half, shifted into place and widened as integers. derived name. */
static inline Vec4 halfToVec4(const hkHalf &half) /* derived name */
{
    return _mm_castsi128_ps(_mm_set1_epi32((u16)half.value << 16));
}

/* Two materials' values combined by a policy: the smaller one, the
 * geometric mean (zero when the product is not positive) or the larger
 * one. derived name. */
static inline Vec4 combineValues(int policy, const Vec4 &a, const Vec4 &b) /* derived name */
{
    switch (policy) {
    case hknpMaterial::COMBINE_AVG: {
        const Vec4 product = _mm_mul_ps(a, b);
        return _mm_andnot_ps(_mm_cmple_ps(product, _mm_setzero_ps()),
                             _mm_mul_ps(product, _mm_rsqrt_ps(product)));
    }
    case hknpMaterial::COMBINE_MIN:
        return _mm_min_ps(a, b);
    default:
        return _mm_max_ps(a, b);
    }
}

/* The cache's friction and restitution from the two bodies' materials, each
 * by the stricter of the two policies; the static friction kept as what it
 * adds to the friction, never below zero. derived name. */
void FUN_00179ed0(hknpManifoldCollisionCache *cache, const hknpMaterial &materialA,
                  const hknpMaterial &materialB) /* derived name */
{
    const u8 frictionPolicy = materialA.frictionCombinePolicy > materialB.frictionCombinePolicy
                                  ? materialA.frictionCombinePolicy
                                  : materialB.frictionCombinePolicy;
    const Vec4 staticFriction =
        _mm_max_ps(halfToVec4(materialA.staticFriction), halfToVec4(materialB.staticFriction));
    const Vec4 friction = combineValues(frictionPolicy, halfToVec4(materialA.dynamicFriction),
                                        halfToVec4(materialB.dynamicFriction));
    const u8 restitutionPolicy =
        materialA.restitutionCombinePolicy > materialB.restitutionCombinePolicy
            ? materialA.restitutionCombinePolicy
            : materialB.restitutionCombinePolicy;
    const Vec4 staticFrictionExtra = _mm_max_ps(_mm_sub_ps(staticFriction, friction), D_14b2060[2]);
    const Vec4 restitution = combineValues(restitutionPolicy, halfToVec4(materialA.restitution),
                                           halfToVec4(materialB.restitution));
    cache->restitution.setReal(restitution);
    cache->friction.setReal(friction);
    cache->staticFrictionExtra.setReal(staticFrictionExtra);
}
