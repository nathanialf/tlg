/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: a direction's squared length across the y axis */
static inline float acrossLength2(const Float4 &direction) /* derived name */
{
    return direction.x * direction.x + direction.z * direction.z;
}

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

/* derived names: the limits FUN_01435e10 sorts a direction by (not traced
 * further) */
struct Zones01435e10 { /* derived name */
    u8 unknown0[0x590];
    float widestAngle;   /* +0x590: degrees from the z axis, the most a direction keeps */
    float smallestAngle; /* +0x594: under it no zone */
};

/* FUN_01435c70: which zone a direction falls in: bit 0 set when its z is not
 * negative; for a direction with x not positive, a horizontal part long
 * enough and outside the vertical cone, 2 for the side, 4 for near behind,
 * 6 or 8 for behind by the angle from the -x axis (called four times by
 * FUN_0141f490) */
int FUN_01435c70(const Zones01435c70 *zones, const Float4 &direction) /* derived name */
{
    if (direction.x > 0.0f)
        return direction.z >= 0.0f ? 1 : 0;
    const float horizontal2 = acrossLength2(direction);
    if (horizontal2 < 1e-10f)
        return direction.z >= 0.0f ? 1 : 0;
    const float horizontal = sqrtf(horizontal2);
    if (horizontal < fabsf(direction.y) * tanf(zones->coneAngle * 0.017453292f))
        return direction.z >= 0.0f ? 3 : 2;
    const float angle = acosf(clamp(-direction.x / horizontal, -1.0f, 1.0f)) * 57.295776f;
    if (horizontal < zones->nearDistance) {
        if (angle < zones->sideAngle)
            return direction.z >= 0.0f ? 5 : 4;
        return direction.z >= 0.0f ? 3 : 2;
    }
    if (angle < zones->rearAngle)
        return direction.z >= 0.0f ? 9 : 8;
    if (angle < zones->sideAngle)
        return direction.z >= 0.0f ? 7 : 6;
    return direction.z >= 0.0f ? 3 : 2;
}

/* derived name: the turn from this file's axis to a direction (leaf_01435fd0.cpp) */
void FUN_01435fd0(void *out, const Float4 &value);

/* derived names: the side a direction falls to: 0 within the smallest angle
 * of the z axis; else the direction, held to the widest angle, is mostly up
 * or down (1, 3: its y over its length across y more than the cosine of 45
 * degrees, made at the first call, its guard 0x5ad3bc0) or to a side (2, 4)
 * (called twice by the function at 0x1424dd1) */
int FUN_01435e10(const Zones01435e10 *zones, const Float4 &direction) /* derived name */
{
    Float4 held;
    const float angle = acosf(clamp(direction.z, -1.0f, 1.0f)) * 57.295776f;
    if (angle < zones->smallestAngle)
        return 0;
    if (angle > zones->widestAngle) {
        Float4A turn;
        FUN_01435fd0(&turn, direction);
        Float4A scaled;
        FUN_013f33a0(&scaled, &turn, zones->widestAngle / angle);
        turn = scaled;
        held = axisZ(turn);
    } else {
        held = direction;
    }
    static const float D_5ad36b8 = cos(0.7853982f);
    const float across = sqrtf(acrossLength2(held)); /* derived name */
    if (fabsf(held.y) / across > D_5ad36b8)
        return held.y >= 0.0f ? 1 : 3;
    return held.x >= 0.0f ? 2 : 4;
}
