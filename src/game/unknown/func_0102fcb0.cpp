/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: FUN_0102fcb0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad01b0(D_15cb5dd, false);
Name D_5ad01b4(D_15cb5e6, false);

/* derived names: the signed axis of a direction's largest lane, x, y or z
 * (FUN_013f3850's call at 0x13f3a3a, into its 16-byte local; the result
 * stored unaligned, `vmovups`, and rax not set: an out parameter): the magnitudes of x and y compared,
 * the larger one's lane and its axis kept (this file's VECTOR_X or
 * VECTOR_Y), then against z's magnitude lane by lane (VECTOR_Z where z is
 * not smaller), and the axis given the sign of the kept lane, built from its
 * bits (`and edx, 0x80000000; or edx, 0x3f800000`). */
// NONMATCHING: 2/102 single-unit (397 bytes, base 442): the same selects and stores, but the base
// turns lane 0's pick into a value select (Z's lane loaded from the global, the copy's forwarded) and
// keeps pointers for lanes 1 to 3, where this keeps pointers on all four (and pushes rbx); 3 compiles.
void FUN_013f3b50(Float4 &out, const Vec4 &direction) /* derived name */
{
    const float x = lane(direction, 0);
    const float y = lane(direction, 1);
    const float z = lane(direction, 2);
    const Vec4 sx = simdFromFloat(x);
    const Vec4 sy = simdFromFloat(y);
    const Vec4 sz = simdFromFloat(z);
    const float ax = x > 0.0f ? x : -x;
    const float ay = y > 0.0f ? y : -y;
    const float az = fabsf(z);
    const Vec4 sax = simdFromFloat(ax);
    const Vec4 say = simdFromFloat(ay);

    const bool xLarger = ax > ay;
    const Vec4 &largest = xLarger ? sax : say;
    const Vec4 &value = xLarger ? sx : sy;
    const Float4 axis = reinterpret_cast<const Float4 &>(xLarger ? VECTOR_X : VECTOR_Y);
    const float kept = lane(value, 0);
    const Vector4 &zAxis = VECTOR_Z;

    const float &sign = lane(largest, 0) > az ? kept : lane(sz, 0);
    const unsigned bits = (reinterpret_cast<const unsigned &>(sign) & 0x80000000u) | 0x3f800000u;
    const float s = reinterpret_cast<const float &>(bits);
    const float *a0 = lane(largest, 0) > az ? &axis.x : &lane(zAxis.v, 0);
    const float *a1 = lane(largest, 1) > az ? &axis.x : &lane(zAxis.v, 0);
    const float *a2 = lane(largest, 2) > az ? &axis.x : &lane(zAxis.v, 0);
    const float *a3 = lane(largest, 3) > az ? &axis.x : &lane(zAxis.v, 0);
    out = Float4(a0[0] * s, a1[1] * s, a2[2] * s, a3[3] * s);
}

/* derived name: the axis of a direction's smallest lane, x, y or z: the
 * magnitudes of x and y compared, the smaller one's lane and its axis kept
 * (this file's VECTOR_X or VECTOR_Y), then against z's magnitude lane by
 * lane (VECTOR_Z where z is not larger). An out parameter, as
 * FUN_013f3b50's (0x103014b: `lea rdi, [rbp-0x40]; lea rsi, [rbp-0x30]`,
 * the result read back as floats, rax not used). */
// NONMATCHING: 317 bytes for 312, 43 of 80 instructions (round 1768F, 5 compiles): the selects, the
// lanes' loads through `or`, the copy on the stack and the four picks are the base's. What remains is
// the axis's copy: the base reads its first two lanes as two 32-bit loads and its last two as one
// 64-bit load split over two stores (0x13f35d5, 0x13f35f1: a 16-byte copy of a plain four-float
// struct, cut at +4 and +8), where four lanes handed to Float4's constructor are read as two 64-bit
// loads. Lead: the axis copied whole from the unit's constant as plain floats (the copy the sibling
// above writes with a cast; no form without one found). Mechanisms measured: the smallest vector is a
// COPY (its lanes 1 to 3 loaded before the axis); each pick is `>=` between two pointer VARIABLES
// (clang emits a select at once and the base's `jae` over the Z address stays; with address
// expressions the branch form is canonicalised to `<` and the pick's default flips).
void FUN_013f3530(Float4 &out, const Vec4 &direction) /* derived name */
{
    const float x = lane(direction, 0);
    const float y = lane(direction, 1);
    const float ax = x > 0.0f ? x : -x;
    const float ay = y > 0.0f ? y : -y;
    const float az = fabsf(lane(direction, 2));
    const Vector4 xs(ax, ax, ax, ax);
    const Vector4 ys(ay, ay, ay, ay);
    const Vector4 smallest = ax >= ay ? ys : xs;
    const Vec4 &chosen = ax >= ay ? VECTOR_Y.v : VECTOR_X.v;
    const Float4 axis(lane(chosen, 0), lane(chosen, 1), lane(chosen, 2), lane(chosen, 3));
    const float *const axisLanes = &axis.x;
    const float *const zLanes = &lane(VECTOR_Z.v, 0);
    Vec4 result;
    for (int i = 0; i < 4; ++i) {
        const float *lanes = lane(smallest.v, i) >= az ? zLanes : axisLanes;
        lane(result, i) = lanes[i];
    }
    out = Float4(lane(result, 0), lane(result, 1), lane(result, 2), lane(result, 3));
}
