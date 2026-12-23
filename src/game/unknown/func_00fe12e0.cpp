/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00fe12e0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5acf730(D_15cb5dd, false);
Name D_5acf734(D_15cb5e6, false);

#include "tlg_game_object016c02b0.h"
#include "tlg_math.h"

/* FUN_013e8590 */
Record013e8590::Record013e8590() : unknown20()
{
    unknown40 = Float4(VECTOR_W);
    values.resize(3);
}

#include <algorithm>

/* derived names: the halves of a turn from its cosine, lane by lane over
 * this file's constants: the cosine clamped to [VECTOR_MINUS_ONE,
 * VECTOR_ONE] in each lane, then sqrt((1 - c) / 2) in x, y and z and
 * sqrt((1 + c) / 2) in w, written into `out` (called by FUN_00fdf160,
 * FUN_0116ef40 and FUN_0141f490). The squares are made one vector and
 * kept from going below zero (`vmaxps`); the four roots of its lanes are
 * one vector root after SLP (`vrsqrtps` with its Newton step). */
/* Each lane's half product is followed by its difference from VECTOR_HALF's
 * lane (the base's registers: x's lane is loaded while the fourth product's
 * input is live, y's and z's after it). */
void FUN_013e9220(Float4 *out, float cosine) /* derived name */
{
    const Vector4 &low = VECTOR_MINUS_ONE;
    const Vector4 &high = VECTOR_ONE;
    const Vector4 &half = VECTOR_HALF;
    const float x = cosine < lane(low.v, 0) ? lane(low.v, 0) : std::min(lane(high.v, 0), cosine);
    const float y = cosine < lane(low.v, 1) ? lane(low.v, 1) : std::min(lane(high.v, 1), cosine);
    const float z = cosine < lane(low.v, 2) ? lane(low.v, 2) : std::min(lane(high.v, 2), cosine);
    const float w = cosine < lane(low.v, 3) ? lane(low.v, 3) : std::min(lane(high.v, 3), cosine);
    const float hx = x * 0.5f;
    const float sx = lane(half.v, 0) - hx;
    const float hy = y * 0.5f;
    const float sy = lane(half.v, 1) - hy;
    const float hz = z * 0.5f;
    const float sz = lane(half.v, 2) - hz;
    const float hw = w * 0.5f;
    const float cw = lane(half.v, 3) + hw;
    const Vec4 squares = _mm_max_ps(_mm_setr_ps(sx, sy, sz, cw), _mm_setzero_ps());
    out->x = sqrtf(component<0>(squares));
    out->y = sqrtf(component<1>(squares));
    out->z = sqrtf(component<2>(squares));
    out->w = sqrtf(component<3>(squares));
}

#include "tlg_game_aim010c25d0.h"
#include "tlg_game_object014068b0.h"

/* derived name: a joint bent toward another's x axis: the third joint's x
 * axis seen from the inverse of its rotation (w not negative), added to this
 * file's VECTOR_X and made unit length (VECTOR_X when too short); its cross
 * product with VECTOR_Z scaled by the record's float is a turn about z of
 * VECTOR_W, which, made unit length, is the first joint's rotation
 * (FUN_00fdf160 runs the four records) */
void FUN_00fe1740(Record016c02b0 *self) /* derived name */
{
    Float4A rotation;
    Float4A axis;
    rotation = VECTOR_W.floats();
    rotation = self->owner->entryRotation(self->joints[2]);
    makeWPositive(rotation);
    rotation = Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w);
    axis = Float4(VECTOR_X);
    FUN_0134b990(&rotation, &axis);
    const Float4Data x = VECTOR_X.data();
    const float sumX = x.x + axis.x;
    const float sumY = x.y + axis.y;
    const float sumZ = x.z + axis.z;
    axis.x = sumX;
    axis.y = sumY;
    axis.z = sumZ;
    const float lengthSquared = sumX * sumX + sumY * sumY + sumZ * sumZ;
    if (fabsf(lengthSquared) > 1e-10f) {
        const float scale = lengthSquared >= 1e-30f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        axis.x *= scale;
        axis.y *= scale;
        axis.z *= scale;
    } else {
        axis = x;
    }
    const Float4A across = crossProduct(axis, VECTOR_Z);
    const Float4A &bent =
        turnedAbout(VECTOR_W, 2, across.x * self->unknown20, across.y * self->unknown20);
    Entry00c14000 *entries = self->owner->poses;
    entries[self->joints[0]].transform.rotation.xyzw = normalizedRotation(bent);
}

/* derived name: the name the object is made under */
extern const char D_15c5ed7[17];

/* derived name: the complete constructor (called by the creator
 * FUN_00fdb570): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the members, then the name set and the pointers after it cleared
 * (FUN_00f6f220's form) */
// NONMATCHING: 2197 bytes for 1717 (round 2176B). Every instruction is the base's but the two records at
// +0x330 and +0x380: the base calls FUN_013e8590 for each (0xfdba1d, 0xfdba29), here the unit's inliner
// takes it: its price is 215 against -O2's 225. The record's constructor lacks some 10 of price that
// leave no byte in its own row.
Object016c02b0::Object016c02b0(const Name &name)
    : Object00c1b7f0(name), unknown194(), _debug_disp_contact_ray(0), _debug_disp_pin(1)
{
    unknown1cc = false;
    unknown1d0 = -1;
    unknown1d4 = -1;
    active1d8 = 0;
    unknown1dc = 0;
    name1c8 = Name(D_15c5ed7, false);
    registry = 0;
    unknown1f8 = 0;
    unknown200 = 0;
}
