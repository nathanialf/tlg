/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"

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

static inline float inverseLength00978050(const float *v) /* derived name */
{
    const float lengthSquared = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    const float epsilon = 1e-5f;
    return lengthSquared - epsilon * epsilon > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
}

/* derived name: a direction scaled to the length 1 (0 for one of no length) */
static inline void normalise00978050(float *v) /* derived name */
{
    const float inverse = inverseLength00978050(v);
    v[0] *= inverse;
    v[1] *= inverse;
    v[2] *= inverse;
}

/* derived names: 1 when the state at +0x280 is set and in state 1, the
 * mode at +0x1d0 is 3, the float at +0x47c is above the one at +0x478, and
 * the angle between the directions of the bodies at +0x1c0 and +0x1b8
 * (acosf of their normalised dot product, clamped to [-1, 1], in degrees)
 * is over the one at +0x480, else 0. Called by FUN_00301ea0 (twice) and
 * FUN_00373310. */
// NONMATCHING: 73/77 at 382 bytes of 382 (round 2174D): both directions normalised in copies and the plain
// dot product give the base's factored form (the sum times one inverse length, then the other: 0x978188,
// 0x97818c). Left: the sum's order, (x + z) + y in the base (0x978178, 0x978184), (y + z) + x here. The unit's
// Reassociate puts the lowest-ranked product last, a load's rank its place in the block: here x is read first,
// in the base y. The terms written y, x, z change nothing in the sum (compiled).
int FUN_00978050(Object00978050 *self) /* derived name */
{
    if (self->state280 && self->mode1d0 == 3 && self->state280->unknown13c == 1 &&
        self->unknown47c > self->unknown478) {
        const float *front = self->body1c0->direction2c0;
        float a[3] = {front[0], front[1], front[2]};
        normalise00978050(a);
        const float *otherFront = self->other1b8->direction2c0;
        float b[3] = {otherFront[0], otherFront[1], otherFront[2]};
        normalise00978050(b);
        float cosine = b[0] * a[0] + b[1] * a[1] + b[2] * a[2];
        cosine = cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f);
        if (acosf(cosine) * 57.295776f > self->angle480)
            return 1;
    }
    return 0;
}

/* derived name: the x axis of a rotation (the first column of its matrix),
 * the quaternion's squared length divided out */
static inline void xAxis00978050(const Float4 &q, float *axis) /* derived name */
{
    const float inverse = 1.0f / (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    axis[0] = (q.x * q.x - q.y * q.y - q.z * q.z + q.w * q.w) * inverse;
    axis[1] = 2.0f * (q.x * q.y + q.w * q.z) * inverse;
    axis[2] = 2.0f * (q.x * q.z - q.w * q.y) * inverse;
}

/* derived names: 1 unless the mode at +0x1d0 is 4 and the int at +0x3e0 is
 * not 1; then 1 when the two points are as far apart as the limit's
 * distance, or the x axes of the two rotations are as far apart as the
 * limit's angle (acosf of their normalised dot product, clamped to [-1,
 * 1], in degrees), else 0. The limit is the one at +0x98 when the speed
 * (the distance from +0x450 to +0x440 times +0x8fc, at most +0x8f8) is
 * +0x8f4 or more, else the one at +0xa0. Called by FUN_00978a10 and
 * FUN_010eab40. */
// NONMATCHING: 171/178 at 839 bytes of 839 (round 2174D, the text of round 1767E: (1) below is gone). The two directions
// normalised in place and the plain dot product give the base's factored form (the sum times one
// inverse length, then the other: 0x9784b7, 0x9784bc); the products written over the unnormalised
// axes with the two inverses gave (x + y) + z. What remains, in the function's order: (1) the
// axis's squared length: the base adds (y*y + x*x) + z*z (0x9782e0, 0x9782e9; 0x9783a6, 0x9783ae),
// here (x*x + z*z) + y*y, and the sum w*z + y*x is scheduled after the two products that follow it
// in the base (0x9782ba); the axis written with three divisions (compiled once) moves the doubling
// onto the reciprocal and is worse; (2) the first limit's select: `cmovae rcx, rax` with the slow
// limit's address as the default (0x978484), here the fast one's with `cmovb` (the second select,
// after acosf, is the base's); `speed < limit ? slow : fast` and `limit <= speed ? fast : slow`
// give the same or worse; (3) the dot product's sums commuted: `z + y` then `x + sum` in the base
// (0x9784a7, 0x9784b3), `y + z` then `sum + x` here, and the clamp's `vandps` before its `vandnps`.
// Round 1769E (no source change; the unit's IR and machine dumps read): (1) is not the source's
// association: this unit's IR already holds the base's `(y2 + x2) + z2` for both axes through the
// last IR pass; the Machine InstCombiner rewrites it to `y2 + (x2 + z2)` (X86's reassociation
// pattern, taken when the root has slack in its trace: MachineCombiner.cpp's
// improvesCriticalPathLen compares the new depth with the old plus the root's slack). The base
// kept both axes' sums and rewrote the distance's (0x978242), so there the two axis roots have no
// slack: nothing in the trace below them (the speed's chain to the first limit's compare) is
// longer than they are. (2) the IR's select is `speed < limit ? slow : fast` for both limits
// (InstCombine turns the `>=` branch round); the second is commuted by the two-address pass
// (TwoAddressInstructionPass.cpp's isProfitableToCommute: the operand defined nearer becomes the
// tied one), the first is not here and is in the base. Lead: one cause for both: what the trace
// from the first axis's block holds below it (the speed and the first select) differs from the
// base's before the combiner runs; find the form of the speed or the select that is no longer
// than the axis roots.
int FUN_009781d0(Object00978050 *self, const Float4 &from, const Float4 &to,
                 const Float4 &rotationA, const Float4 &rotationB) /* derived name */
{
    if (self->mode1d0 != 4 || self->unknown3e0 == 1)
        return 1;
    const float dx = to.x - from.x;
    const float dy = to.y - from.y;
    const float dz = to.z - from.z;
    const float distance = sqrtf(dx * dx + dz * dz + dy * dy);
    float axisA[3];
    xAxis00978050(rotationA, axisA);
    normalise00978050(axisA);
    float axisB[3];
    xAxis00978050(rotationB, axisB);
    normalise00978050(axisB);
    const float sx = self->point440[0] - self->point450[0];
    const float sy = self->point440[1] - self->point450[1];
    const float sz = self->point440[2] - self->point450[2];
    float speed = sqrtf(sx * sx + sy * sy + sz * sz) * self->speedScale8fc;
    speed = speed < self->speedMax8f8 ? speed : self->speedMax8f8;
    if (distance <
        (speed >= self->speedLimit8f4 ? self->fastLimit.distance : self->slowLimit.distance)) {
        float cosine = axisB[0] * axisA[0] + axisB[1] * axisA[1] + axisB[2] * axisA[2];
        cosine = cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f);
        if (acosf(cosine) * 57.295776f <
            (speed >= self->speedLimit8f4 ? self->fastLimit.angle : self->slowLimit.angle))
            return 0;
    }
    return 1;
}
