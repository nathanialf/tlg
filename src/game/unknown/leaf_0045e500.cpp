/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_object00441e80.h"

#include <algorithm>

/* derived name: a float whose exponent is all ones and whose mantissa is not
 * zero (the exponent tested first) */
static inline bool isNotANumber(float value)
{
    union {
        float f;
        u32 u;
    } bits;

    bits.f = value;
    return (bits.u & 0x7f800000) == 0x7f800000 && (bits.u & 0x7fffff) != 0;
}

/* derived name: a value at least the low bound and at most the high one, as
 * its own inline helper (COOKBOOK 11800) */
template <class T> static inline T clamp(T value, T low, T high)
{
    return value < low ? low : std::min(value, high);
}

/* derived name: a direction with no length (its three lanes zero) */
static inline bool isZero(const Float4 &v)
{
    return v.x == 0.0f && v.y == 0.0f && v.z == 0.0f;
}

/* derived names: the angle between the facing and the direction (0 for a
 * cosine that is not a number), and on which side the direction lies (the
 * facing's x by the direction's z less its z by the direction's x); under
 * 90 degrees and with a facing, the turn grows by the amount, the full
 * amount at 0 degrees falling to none at 60, toward that side (4 call sites
 * through FUN_00441e80) */
// NONMATCHING: 7/81, 312 bytes for 340: the 0-to-60 weight is the base's select (clamp() as
// its own helper); left: (a) the base keeps the acos argument's second clamp whole (`vminss`,
// `vcmpltss; vandnps` against -1.0) where the build drops its low test after the first clamp;
// (b) the facing's three lane tests are `setne` values or-ed after the angle test in the base,
// branches in the build; (c) the amount spilled at entry in the base. 2 compiles.
void FUN_0045e500(Object00441e80 *self, float x, float y, float z, float amount) /* derived name */
{
    const float fx = self->facing.x;
    const float fy = self->facing.y;
    const float fz = self->facing.z;
    const float cosine = fx * x + fy * y + fz * z;
    float angle = 0.0f;
    bool left = false;
    if (!isNotANumber(cosine)) {
        const float bounded = std::min(std::max(cosine, -1.0f), 1.0f);
        angle = acosf(bounded < -1.0f ? -1.0f : (bounded < 1.0f ? bounded : 1.0f)) * 57.295776f;
        left = fx * z - fz * x >= 0.0f;
    }
    if (angle < 90.0f && !isZero(self->facing)) {
        const float limited = clamp(angle, 0.0f, 60.0f);
        float step = (1.0f - limited / 60.0f) * amount;
        if (!left)
            step = -step;
        self->turn += step;
    }
}
