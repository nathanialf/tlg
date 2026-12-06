/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the limits FUN_01435c70 sorts a direction by, the object
 * FUN_0141f490 hands it (not traced further) */
struct Zones01435c70 { /* derived name */
    u8 unknown0[0x5c];
    float coneAngle; /* +0x5c: degrees from the vertical */
    u8 unknown60[0x4];
    float nearDistance; /* +0x64: of the horizontal part */
    u8 unknown68[0x4];
    float sideAngle; /* +0x6c: degrees from straight behind */
    float rearAngle; /* +0x70 */
};

/* derived name: the value held between the bounds, the high one by
 * minimum (cookbook 11800) */
template <class T> static inline T clamp(T value, T low, T high)
{
    return value < low ? low : (value < high ? value : high);
}

/* FUN_01435c70: which zone a direction falls in: bit 0 set when its z is not
 * negative; for a direction with x not positive, a horizontal part long
 * enough and outside the vertical cone, 2 for the side, 4 for near behind,
 * 6 or 8 for behind by the angle from the -x axis (called four times by
 * FUN_0141f490) */
// NONMATCHING: 389 bytes for 409, the blocks the base's but: z is loaded once at the entry here (the x > 0 and the
// short-horizontal returns of z >= 0 meet and the load is shared), the base loads it in each arm (folded into the
// first's compare); and the (z >= 0) of the near arm is made before its angle test here, in each arm in the base.
int FUN_01435c70(const Zones01435c70 *zones, const Float4 &direction) /* derived name */
{
    const float x = direction.x;
    if (x > 0.0f)
        return direction.z >= 0.0f;
    const float y = direction.y;
    const float z = direction.z;
    const float horizontal2 = x * x + z * z;
    if (horizontal2 < 1e-10f)
        return z >= 0.0f;
    const float horizontal = sqrtf(horizontal2);
    if (horizontal < tanf(zones->coneAngle * 0.017453292f) * fabsf(y))
        return (z >= 0.0f) | 2;
    const float angle = acosf(clamp(-x / horizontal, -1.0f, 1.0f)) * 57.295776f;
    if (horizontal < zones->nearDistance) {
        if (angle < zones->sideAngle)
            return (z >= 0.0f) | 4;
        return (z >= 0.0f) | 2;
    }
    if (angle < zones->rearAngle)
        return (z >= 0.0f) | 8;
    if (angle < zones->sideAngle)
        return (z >= 0.0f) | 6;
    return (z >= 0.0f) | 2;
}
