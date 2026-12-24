/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_unitdirection.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: an object with a direction at +0x2c0: x, y and z are read
 * (0x9780a5 to 0x9780b5); that it is a vector of four lanes is inferred, from
 * its place (aligned to 16) and from the same text over one in FUN_0083ede0 */
struct Body00978050 /* derived name */
{
    u8 unknown0[0x2c0];
    Float4A direction2c0; /* +0x2c0 */
};

struct State00978050 /* derived name */
{
    u8 unknown0[0x13c];
    int unknown13c; /* +0x13c */
};

/* derived names: a pair of limits, a distance and an angle in degrees
 * (FUN_009781d0) */
struct Limit00978050 /* derived name */
{
    float distance; /* +0x0 */
    float angle;    /* +0x4 */
};

struct Object00978050 /* derived name */
{
    u8 unknown0[0x98];
    Limit00978050 fastLimit; /* +0x98: at the speed +0x8f4 or over it */
    Limit00978050 slowLimit; /* +0xa0 */
    u8 unknowna8[0x110];
    Body00978050 *other1b8; /* +0x1b8 */
    Body00978050 *body1c0;  /* +0x1c0 */
    u8 unknown1c8[0x8];
    int mode1d0; /* +0x1d0 */
    u8 unknown1d4[0xac];
    State00978050 *state280; /* +0x280 */
    u8 unknown288[0x158];
    int unknown3e0; /* +0x3e0 */
    u8 unknown3e4[0x5c];
    float point440[3]; /* +0x440 */
    u8 unknown44c[0x4];
    float point450[3]; /* +0x450 */
    u8 unknown45c[0x1c];
    float unknown478; /* +0x478 */
    float unknown47c; /* +0x47c */
    float angle480;   /* +0x480: degrees */
    u8 unknown484[0x470];
    float speedLimit8f4; /* +0x8f4 */
    float speedMax8f8;   /* +0x8f8 */
    float speedScale8fc; /* +0x8fc */
};

/* derived names: 1 when the state at +0x280 is set and in state 1, the
 * mode at +0x1d0 is 3, the float at +0x47c is above the one at +0x478, and
 * the angle between the directions of the bodies at +0x1c0 and +0x1b8
 * (acosf of their normalised dot product, clamped to [-1, 1], in degrees)
 * is over the one at +0x480, else 0. Called by FUN_00301ea0 (twice) and
 * FUN_00373310. */
int FUN_00978050(Object00978050 *self) /* derived name */
{
    if (self->state280 && self->mode1d0 == 3 && self->state280->unknown13c == 1 &&
        self->unknown47c > self->unknown478) {
        Float4A direction = self->body1c0->direction2c0;
        makeUnit(direction);
        Float4A other = self->other1b8->direction2c0;
        makeUnit(other);
        float cosine = dot(direction, other);
        cosine = cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f);
        if (acosf(cosine) * 57.295776f > self->angle480)
            return 1;
    }
    return 0;
}

/* derived name: the x axis of a rotation (the first column of its matrix),
 * the quaternion's squared length divided out */
static inline void xAxis00978050(const Float4 &q, Float4A &axis) /* derived name */
{
    const float inverse = 1.0f / (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    axis.x = (q.x * q.x - q.y * q.y - q.z * q.z + q.w * q.w) * inverse;
    axis.y = 2.0f * (q.x * q.y + q.w * q.z) * inverse;
    axis.z = 2.0f * (q.x * q.z - q.w * q.y) * inverse;
}

/* derived names: 1 unless the mode at +0x1d0 is 4 and the int at +0x3e0 is
 * not 1; then 1 when the two points are as far apart as the limit's
 * distance, or the x axes of the two rotations are as far apart as the
 * limit's angle (acosf of their normalised dot product, clamped to [-1,
 * 1], in degrees), else 0. The limit is the one at +0x98 when the speed
 * (the distance from +0x450 to +0x440 times +0x8fc, at most +0x8f8) is
 * +0x8f4 or more, else the one at +0xa0. Called by FUN_00978a10 and
 * FUN_010eab40. Inferred: the cosine is worked out behind the two axes and
 * not where it is used; the order of its sum (0x9784a7, 0x9784b3) and of its
 * clamp (0x9784ce, 0x9784d2) is that text's. */
int FUN_009781d0(Object00978050 *self, const Float4 &from, const Float4 &to,
                 const Float4 &rotationA, const Float4 &rotationB) /* derived name */
{
    if (self->mode1d0 != 4 || self->unknown3e0 == 1)
        return 1;
    const float dx = to.x - from.x;
    const float dy = to.y - from.y;
    const float dz = to.z - from.z;
    const float distance = sqrtf(dx * dx + dz * dz + dy * dy);
    Float4A axisA;
    xAxis00978050(rotationA, axisA);
    makeUnit(axisA);
    Float4A axisB;
    xAxis00978050(rotationB, axisB);
    makeUnit(axisB);
    float cosine = dot(axisA, axisB);
    cosine = cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f);
    const float sx = self->point440[0] - self->point450[0];
    const float sy = self->point440[1] - self->point450[1];
    const float sz = self->point440[2] - self->point450[2];
    float speed = sqrtf(sx * sx + sy * sy + sz * sz) * self->speedScale8fc;
    speed = speed < self->speedMax8f8 ? speed : self->speedMax8f8;
    /* one answer for both limits: the speed and its limit are kept over the
     * call of acosf (0x97848e, 0x978498) and compared again (0x9784fa) */
    const bool fast = speed >= self->speedLimit8f4;
    if (distance < (fast ? self->fastLimit.distance : self->slowLimit.distance)) {
        if (acosf(cosine) * 57.295776f < (fast ? self->fastLimit.angle : self->slowLimit.angle))
            return 0;
    }
    return 1;
}
