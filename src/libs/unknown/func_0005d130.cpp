/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include <smmintrin.h>

#include "tlg_hk_reflect.h"

/* The body moved to a position unless it is there within the tolerance: the
 * transform copied before the test (its columns' addresses then stay in the
 * entry, so the second block loads and stores through them), the translation
 * replaced, the columns' w lanes kept. */
void hknpWorld::FUN_0005d130(int bodyId, const Vec4 &position, int activation)
{
    hknpBody &body = bodyManager.bodies[bodyId];
    hkTransform transform = body.transform;
    const Vec4 difference = hkMath::quadFabs(_mm_sub_ps(transform.translation, position));
    const __m128i all = _mm_set1_epi32(-1);
    const __m128 xyz = _mm_blend_ps(_mm_setzero_ps(), _mm_castsi128_ps(all), 7);
    if (_mm_testc_si128(_mm_castps_si128(_mm_and_ps(_mm_cmple_ps(difference, D_14b2060[35]), xyz)),
                        _mm_castps_si128(xyz))) {
        return;
    }

    transform.translation = position;
    body.setTransformKeepingW(transform);
    FUN_0005c900(hknpBodyId(bodyId), HK_NULL, 0, activation);

    if (body.motionId == 0) {
        signals.staticBodyMovedSignal.fire(this, bodyId);
    }
    signals.bodyChangedSignal.fire(this, bodyId);
}
