/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_rotation.h"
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
// NONMATCHING: 317 bytes for 312, 43 of 80 instructions (rounds 1768F, 1800F, 1802F: 9 compiles).
// The direction is a four-byte aligned Float4: the base reads x and y with one `vmovq` (0x13f3552),
// which an aligned type widens to a 16-byte `vmovaps`. The selects, the lanes' loads through `or`,
// the copy on the stack and the four picks are the base's. What remains is the axis's copy: the base
// reads lanes 0 and 1 as two 32-bit loads and lanes 2 and 3 as one 64-bit load split over two
// stores (0x13f35d5, 0x13f35f1; the sibling above copies its axis the same way at 0x13f3c45), where
// this reads two 64-bit loads. Mechanism (IR before GVN, round 1802F): the four lane loads are i32
// (only stored), lane 0's aligned 16 and lane 2's aligned 8, and GVN widens each over its
// neighbour; for the base's cut lane 0's load must not be an over-aligned integer load when GVN
// reaches lane 1 (a float use of it, or an alignment under 8), lane 2's must. Measured and taken
// back: the vector picks of tlg_game_vector.h's selectLess (axis and smallest as its results:
// the picks' defaults flip, `cmovb`, and the axis's copy becomes one 16-byte move; inline cost
// 250 against 505), an if/else assigning smallest and axis (branches stay, 255 bytes), the axis
// built lane by lane from two address picks (vectorised into `vblendvps`). Mechanisms measured
// before: the smallest vector is a COPY (its lanes 1 to 3 loaded before the axis); each pick is
// `>=` between two pointer VARIABLES (clang emits a select at once and the base's `jae` over the Z
// address stays; with address expressions the branch form is canonicalised to `<` and the pick's
// default flips). Inline cost into FUN_0102ff00 at stage 1: 210 against 337 (inlined; the base
// calls it at 0x103014b).
void FUN_013f3530(Float4 &out, const Float4 &direction) /* derived name */
{
    const float x = direction.x;
    const float y = direction.y;
    const float ax = x > 0.0f ? x : -x;
    const float ay = y > 0.0f ? y : -y;
    const float az = fabsf(direction.z);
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

/* derived names: a vector turned from one direction toward another by the
 * fraction `t` of the angle between them, its length the lengths' blend:
 * zero when either is shorter than 1e-30's root; where the two are parallel
 * the plain blend set and its length restored, and where that vanishes too
 * (opposite directions) the blend of the two turned a quarter about
 * FUN_013f3530's axis; otherwise the first direction turned through
 * FUN_0134b990 about the cross product by `t` of the angle (acosf of the
 * clamped cosine, in degrees), the turn's half angle's sine as the cosine a
 * quarter turn back over this file's VECTOR_HALF, its cosine in w. The
 * same text is in six other files (FUN_010c38d0, FUN_0113e970,
 * FUN_01165d40, FUN_011b1830, FUN_012805f0, FUN_012cf740), each over its own
 * constants, all calling the one FUN_013f3530 of this file. */
// NONMATCHING: rounds 1800F and 1802F, 11 compiles (measured on FUN_012805f0, where FUN_013f3530 is
// only declared: 14/296, 1431 bytes for 1472): the blocks, calls, splats and stores are the base's.
// The squares are summed in the order that gives the base's loads and association (MachineCombiner
// leaves the last load's square outermost): the first direction's loads x, y, z with (x2 + y2) + z2
// (0x1280615 to 0x1280635), the second's z, x, y with (x2 + z2) + y2 (0x1280647 to 0x128066a). The
// perpendicular is declared before the `if` that may fill it: the base gives it and the turn two
// slots (-0x40 at 0x1030144, -0x50 for the turn), both alive at once there. Left: (1) this file
// inlines FUN_013f3530 (inline cost 210 against 337), the base calls it, and so does the module,
// so the callee's true form must cost more; (2) after its call the base keeps the direction's lanes
// in spills (it knew FUN_013f3530 leaves its argument alone), a single unit reloads them from the
// local; (3) the registers from the first loads on (xmm5, xmm9, xmm14 in the base) and the base's
// early spill of the second direction's z (-0x60, 0x1280661).
void FUN_0102ff00(Float4A *out, const Float4 *from, const Float4 *to, float t) /* derived name */
{
    const float fromSq = from->x * from->x + from->z * from->z + from->y * from->y;
    const float toSq = to->z * to->z + to->y * to->y + to->x * to->x;
    if (fromSq < 1e-30f || toSq < 1e-30f) {
        out->set(0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    const float fromInv = 1.0f / sqrtf(fromSq);
    const float toInv = 1.0f / sqrtf(toSq);
    const Float4 a(from->x * fromInv, from->y * fromInv, from->z * fromInv, from->w);
    const float bx = to->x * toInv;
    const float by = to->y * toInv;
    const float bz = to->z * toInv;
    const float s = 1.0f - t;
    const float length = fromSq * fromInv * s + toSq * toInv * t;
    const float cx = a.y * bz - a.z * by;
    const float cy = a.z * bx - a.x * bz;
    const float cz = a.x * by - a.y * bx;
    const float crossSq = cx * cx + cy * cy + cz * cz;
    Float4 p;
    if (crossSq < 1e-30f) {
        out->set(t * to->x + s * from->x, t * to->y + s * from->y, t * to->z + s * from->z,
                 t * to->w + s * from->w);
        float sq = out->x * out->x + out->y * out->y + out->z * out->z;
        if (sq < 1e-30f) {
            FUN_013f3530(p, a);
            const float ux = p.y * a.z - p.z * a.y;
            const float uy = p.z * a.x - p.x * a.z;
            const float uz = p.x * a.y - p.y * a.x;
            const float vx = by * p.z - bz * p.y;
            const float vy = bz * p.x - bx * p.z;
            const float vz = bx * p.y - by * p.x;
            out->set(ux * s + vx * t, uy * s + vy * t, uz * s + vz * t, 0.0f);
            sq = out->x * out->x + out->y * out->y + out->z * out->z;
        }
        const float scale = (sq < 1e-30f ? 0.0f : 1.0f / sqrtf(sq)) * length;
        out->x = out->x * scale;
        out->y = out->y * scale;
        out->z = out->z * scale;
        return;
    }
    const float crossInv = 1.0f / sqrtf(crossSq);
    const float x = cx * crossInv;
    const float y = cy * crossInv;
    const float z = cz * crossInv;
    const float cosine = a.x * bx + a.y * by + a.z * bz;
    const float degrees =
        acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f * t;
    Vector4 turn = VECTOR_W;
    const Vector4 &half = VECTOR_HALF;
    const float hx = (degrees * lane(half.v, 0) - 90.0f) * 0.017453292f;
    const float hy = (degrees * lane(half.v, 1) - 90.0f) * 0.017453292f;
    const float hz = (degrees * lane(half.v, 2) - 90.0f) * 0.017453292f;
    const float hw = degrees * 0.017453292f * lane(half.v, 3);
    const float sx = cosf(hx);
    const float sy = cosf(hy);
    const float sz = cosf(hz);
    const float cw = cosf(hw);
    lane(turn.v, 0) = x * sx;
    lane(turn.v, 1) = y * sy;
    lane(turn.v, 2) = z * sz;
    lane(turn.v, 3) = cw;
    out->set(a.x, a.y, a.z, a.w);
    FUN_0134b990(&reinterpret_cast<const Float4A &>(turn), out);
    out->set(length * out->x, length * out->y, length * out->z, out->w);
}
