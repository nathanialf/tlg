/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016c0e28.h"
#include "tlg_game_vector.h"
#include "tlg_game_rotation.h"
#include "tlg_libc.h"
#include "tlg_math.h"

#include <algorithm>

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
/* kept out of line (NOINLINE): the base calls it at its only site (0x13f3a3a in FUN_013f3850) and
 * holds no inlined copy of its body in any function (twin24.py: no host at 0.50 or more) */
NOINLINE void FUN_013f3b50(Float4 &out, const Vec4 &direction) /* derived name */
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

/* derived names: a rotation's vector part given the length its w calls
 * for, over this file's constants: the roots of VECTOR_ONE's lanes less
 * w squared (not under zero) as the length; where x, y and z have a squared
 * length above 1e-10 they are made unit length and scaled by it, w kept;
 * else FUN_013f3b50's signed axis of the largest lane scaled by it, w kept
 * (VECTOR_MASK_W's pick, read through the address chosen); then VECTOR_W's
 * lane wherever w reaches VECTOR_ONE's. Its only base caller is
 * FUN_013f3670 (0x13f382a). */
// NONMATCHING: 32/166, 763 bytes for 760 (round 1826F, 4 compiles). The base's blocks, the four
// roots (`vmaxss` with 0, the estimate and the zero test), the squared length's chain (y2 + x2, then
// + z2, 0x13f395d), the unit's products (the inverse by the root, then by x read again after the
// root's call, 0x13f39a5) and the last picks (`cmovae` of the two vectors' addresses, lane 0's
// value select, 0x13f3adc on) are here. Left: (1) the roots: the base interleaves the three lanes
// and loads VECTOR_ONE's x, z, y first (0x13f3886), here each lane in turn; (2) the pick by
// VECTOR_MASK_W: the base copies the four lanes as integers into the picked vector (0x13f3ac5, the
// select over Float4A of tlg_game_vector.h), here the select over Vec4 builds them with `vinsertps`
// and stores once; the last picks need the picked vector and VECTOR_W of one type, which the
// Float4A select does not give; (3) w kept in a spill (-0x54) from the first load, the registers.
void FUN_013f3850(Vec4 &out, const Vec4 &rotation) /* derived name */
{
    const float w = lane(rotation, 3);
    const float ww = w * w;
    const Float4A length(sqrtf(std::max(0.0f, lane(VECTOR_ONE.v, 0) - ww)),
                         sqrtf(std::max(0.0f, lane(VECTOR_ONE.v, 1) - ww)),
                         sqrtf(std::max(0.0f, lane(VECTOR_ONE.v, 2) - ww)),
                         sqrtf(std::max(0.0f, lane(VECTOR_ONE.v, 3) - ww)));
    const float x = lane(rotation, 0);
    const float y = lane(rotation, 1);
    const float z = lane(rotation, 2);
    const float squared = x * x + y * y + z * z;
    Vec4 scaled;
    if (fabsf(squared) > VECTOR_EPSILON_SQ_VALUE) {
        const float inverse = 1.0f / sqrtf(std::max(0.0f, squared));
        lane(scaled, 0) = length.x * (lane(rotation, 0) * inverse);
        lane(scaled, 1) = length.y * (lane(rotation, 1) * inverse);
        lane(scaled, 2) = length.z * (lane(rotation, 2) * inverse);
        lane(scaled, 3) = w;
    } else {
        Float4 axis;
        FUN_013f3b50(axis, rotation);
        const Vector4 product(length.x * axis.x, length.y * axis.y, length.z * axis.z,
                              length.w * axis.w);
        scaled = select(product.v, rotation, VECTOR_MASK_W);
    }
    float result[4];
    for (int i = 0; i < 4; ++i)
        result[i] = lane(w >= lane(VECTOR_ONE.v, i) ? VECTOR_W.v : scaled, i);
    for (int i = 0; i < 4; ++i)
        lane(out, i) = result[i];
}

/* derived names: a rotation's turn scaled (`value`, read whole and unaligned,
 * 0x13f3690; the result stored unaligned, 0x13f37e9): the rotation taken lane
 * by lane from itself, or from its opposite where its w is under this file's
 * VECTOR_ZERO's lane; near no turn (w from 0.99999 on) the straight line from
 * no turn, made of unit length; else its w the cosine of the scaled angle and
 * the vector part FUN_013f3850's. Called by FUN_013f33a0 alone (0x13f33a4),
 * which hands the scale on by reference: its call is no sibling call. */
/* `inline`, in the file of its one caller: the link makes it local and turns the scale's address into
 * its value (0x13f3770 multiplies by xmm0 as it came); kept out of line (NOINLINE): the base calls it
 * at its only site, 0x13f33a4 */
NOINLINE inline void FUN_013f3670(void *result, const void *value,
                                  const float &scale) /* derived name */
{
    const Float4Data &rotation = *static_cast<const Float4Data *>(value);
    const Vec4 lanes = rotation.vector();
    const float w = lane(lanes, 3);
    /* the four lanes compared before the opposite is made: lane 0's bound is read in its compare
     * (0x13f36bd), the opposite's store after it (0x13f36c5) */
    const bool turnedX = w < lane(VECTOR_ZERO.v, 0); /* derived name */
    const bool turnedY = w < lane(VECTOR_ZERO.v, 1); /* derived name */
    const bool turnedZ = w < lane(VECTOR_ZERO.v, 2); /* derived name */
    const bool turnedW = w < lane(VECTOR_ZERO.v, 3); /* derived name */
    const Vec4 negated = -lanes;
    const Float4Data opposite = {lane(negated, 0), lane(negated, 1), lane(negated, 2),
                                 lane(negated, 3)};
    const float x = (turnedX ? opposite : rotation).x;
    const float y = (turnedY ? opposite : rotation).y;
    const float z = (turnedZ ? opposite : rotation).z;
    const float kept = (turnedW ? opposite : rotation).w; /* derived name */
    Vec4 turn;
    lane(turn, 0) = x;
    lane(turn, 1) = y;
    lane(turn, 2) = z;
    lane(turn, 3) = kept;
    const float cosine = lane(turn, 3);
    if (cosine >= 0.99999f) {
        const Float4A line(scale * lane(turn, 0), scale * lane(turn, 1), scale * lane(turn, 2),
                           scale * cosine + (1.0f - scale));
        const float inverse =
            1.0f / sqrtf(line.x * line.x + line.y * line.y + line.z * line.z + line.w * line.w);
        *static_cast<Float4 *>(result) =
            Float4(line.x * inverse, line.y * inverse, line.z * inverse, line.w * inverse);
        return;
    }
    if (cosine >= 0.999999f)
        lane(turn, 3) =
            cosine >= 1.0f ? 1.0f : std::min(cosine * scale + (1.0f - scale), 0.99999994f);
    else
        lane(turn, 3) =
            cosf(acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * scale);
    FUN_013f3850(*static_cast<Vec4 *>(result), turn);
}

/* derived name: FUN_013f3670 under the name its 133 callers use. `call; pop rbp;
 * ret` with no frame slot: the scale's address left the function in this file,
 * so the call is no tail call, and the link then handed the value on */
NOINLINE void FUN_013f33a0(void *result, const void *value, float scale) /* derived name */
{
    FUN_013f3670(result, value, scale);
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
/* kept out of line (NOINLINE): the base calls it at all 8 sites (0x103014b, 0x10c3b1b, 0x113ebbb,
 * 0x1165f8b, 0x11b1a7b, 0x11e0ed9, 0x128083b, 0x12cf98b) and holds no inlined copy of its body in any
 * function (twin24.py: no host at 0.50 or more); this build inlined it into FUN_0102ff00 (cost 210
 * against 337) */
NOINLINE void FUN_013f3530(Float4 &out, const Float4 &direction) /* derived name */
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
// NONMATCHING: rounds 1800F, 1802F and 1826F, 13 compiles: with FUN_013f3530 kept out of line (as
// the base, 0x103014b) 26/296, 1452 bytes for 1472; the blocks, calls, splats and stores are the
// base's. The second direction's squares in the source order x, y, z give the base's chain (x2 + z2,
// then y2 + that, 0x102ff65 on) but load x, z, y where the base loads z, x, y (0x102ff57); the first
// direction's x, z, y give the base's loads x, y, z but sum (x2 + y2) then z2 + that, where the base
// adds (y2, x2) then that + z2 (0x102ff41). The parallel blend is written s * from + t * to: the base
// forms s * from first and adds t * to as the first operand (0x10300fb, 0x103010a). Left: the
// registers from the first loads on (xmm5, xmm9, xmm14 in the base); t kept in xmm10 until the third
// block and spilled there (0x102ffa8; here at entry), the second direction's z spilled at once
// (0x102ff71); the final three stores shared by the parallel and the turned paths (0x1030495), which
// needs the parallel path's scale in xmm0 to xmm2.
void FUN_0102ff00(Float4A *out, const Float4 *from, const Float4 *to, float t) /* derived name */
{
    const float fromSq = from->x * from->x + from->z * from->z + from->y * from->y;
    const float toSq = to->x * to->x + to->y * to->y + to->z * to->z;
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
        out->set(s * from->x + t * to->x, s * from->y + t * to->y, s * from->z + t * to->z,
                 s * from->w + t * to->w);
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

/* derived name: the name the object is made under */
extern const char D_15c64c0[13];

/* derived name: the complete constructor (called by the creator
 * FUN_01026650): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, the five arrays given their sizes, then
 * the name set and the pointers after it cleared (FUN_00f6f220's form) */
Object016c0e28::Object016c0e28(const Name &name)
    : Object00c1b7f0(name), unknown194(), DisableFlag(0), _bank_max_angle(10.0f),
      _axis_offset_y(0.58f), _bank_interp_lv(4.5f), _recover_interp_lv(7.0f), _enable_4dir_bank(0),
      _disp_axis(1), _disp_pose(1), unknown3b0(0), unknown4d0(VECTOR_W.v), unknown4e0(VECTOR_W.v)
{
    frames410.resizeOwned(2);
    frames428.resizeOwned(4);
    frames440.resizeOwned(4);
    values458.resizeOwned(4);
    values470.resizeOwned(4);
    unknown230 = false;
    unknown234 = -1;
    unknown238 = -1;
    active23c = 0;
    unknown240 = 0;
    name22c = Name(D_15c64c0, false);
    registry = 0;
    unknown260 = 0;
    unknown268 = 0;
}
