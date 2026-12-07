/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: whether the segment from `from` to `to` meets the box
 * from `min` to `max` (the slab test: on each of the three axes the
 * segment is rejected when both ends lie on one side, else the entry and
 * exit fractions of the slab narrow [0, the largest float]; an axis the
 * segment runs along within 1e-5 needs its start inside the slab). Three
 * callers: FUN_00231170, FUN_003073c0, FUN_0032faa0. */
/* round 1566D: the direction made by a four-float constructor (every lane loaded before the
 * stores, cookbook 36947's mechanism) in a 16-byte aligned type (the base's frame keeps it at
 * -0x20, a 16-byte slot below the canary) */
int FUN_002a49d0(const float *min, const float *max, const float *from, const float *to)
{
    const Float4A direction(to[0] - from[0], to[1] - from[1], to[2] - from[2], to[3]);
    float enter = 0.0f;
    float leave = 3.40282347e+38f;
    for (unsigned long i = 0; i < 3; ++i) {
        if (from[i] < min[i] && to[i] < min[i])
            return 0;
        if (from[i] > max[i] && to[i] > max[i])
            return 0;
        if (fabsf(direction[i]) < 1e-5f) {
            if (from[i] < min[i] || from[i] > max[i])
                return 0;
        } else {
            const float inverse = 1.0f / direction[i];
            const float first = (min[i] - from[i]) * inverse;
            const float second = (max[i] - from[i]) * inverse;
            const float near = second < first ? second : first;
            const float far = first > second ? first : second;
            enter = near > enter ? near : enter;
            leave = far < leave ? far : leave;
            if (enter > leave)
                return 0;
        }
    }
    return 1;
}
