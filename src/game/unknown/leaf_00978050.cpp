/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

/* derived names: an object with a direction at +0x2c0 (x, y, z) */
struct Body00978050 /* derived name */
{
    u8 unknown0[0x2c0];
    float direction2c0[3]; /* +0x2c0 */
};

struct State00978050 /* derived name */
{
    u8 unknown0[0x13c];
    int unknown13c; /* +0x13c */
};

struct Object00978050 /* derived name */
{
    u8 unknown0[0x1b8];
    Body00978050 *other1b8; /* +0x1b8 */
    Body00978050 *body1c0;  /* +0x1c0 */
    u8 unknown1c8[0x8];
    int mode1d0; /* +0x1d0 */
    u8 unknown1d4[0xac];
    State00978050 *state280; /* +0x280 */
    u8 unknown288[0x1f0];
    float unknown478; /* +0x478 */
    float unknown47c; /* +0x47c */
    float angle480;   /* +0x480: degrees */
};

static inline float inverseLength00978050(const float *v) /* derived name */
{
    const float lengthSquared = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    return lengthSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
}

/* derived names: 1 when the state at +0x280 is set and in state 1, the
 * mode at +0x1d0 is 3, the float at +0x47c is above the one at +0x478, and
 * the angle between the directions of the bodies at +0x1c0 and +0x1b8
 * (acosf of their normalised dot product, clamped to [-1, 1], in degrees)
 * is over the one at +0x480, else 0. Called by FUN_00301ea0 (twice) and
 * FUN_00373310. */
// NONMATCHING: the dot product and its scaling only (381 bytes against 382, the rest equal): the base
// sums (x + z) + y and multiplies by inverseA, then inverseB; this build sums (x + y) + z and
// multiplies inverseA by inverseB first (inverseB * inverseA * dot, or the dot taken before
// inverseB, disturb the whole function)
int FUN_00978050(Object00978050 *self) /* derived name */
{
    if (self->state280 && self->mode1d0 == 3 && self->state280->unknown13c == 1 &&
        self->unknown47c > self->unknown478) {
        const float *a = self->body1c0->direction2c0;
        const float inverseA = inverseLength00978050(a);
        const float *b = self->other1b8->direction2c0;
        const float inverseB = inverseLength00978050(b);
        float cosine = (b[0] * a[0] + b[1] * a[1] + b[2] * a[2]) * inverseA * inverseB;
        cosine = cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f);
        if (acosf(cosine) * 57.29578f > self->angle480)
            return 1;
    }
    return 0;
}
