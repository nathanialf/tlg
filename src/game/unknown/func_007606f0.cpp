/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_game_clamp.h"
#include "tlg_game_direction.h"
#include "tlg_game_front0042da30.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_float4_operators.h"

/* derived names: FUN_007606f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 4 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15945c4[20];
extern const char D_1594984[13];
extern const char D_15a2beb[17];
extern const char D_15ca367[8];

Name D_5817364(D_15a2beb, false);
Name D_5817360(D_15ca367, false);
Name D_5817368(D_15945c4, false);
Name D_581736c(D_1594984, false);

/* derived name: a rotation's angles (leaf_00c09230.cpp) */
void FUN_0134ab60(Float4A *angles, const Float4A *rotation); /* derived name */

/* derived name: each lane of a vector divided by `by`, or by this file's
 * VECTOR_ONE's lane where the lane's flag is set (the divisor made into
 * four lanes first) */
static inline void divideLanes(Float4Data &out, const Float4Data &value, const bool *flags,
                               float by)
{
    const Vector4 divisor(by, by, by, by);
    const Vector4 &one = VECTOR_ONE;
    for (int k = 0; k < 4; ++k)
        (&out.x)[k] = (&value.x)[k] / lane((flags[k] ? one : divisor).v, k);
}

/* derived names: the heading of a direction seen from a rotation: the
 * direction reversed and turned into the rotation's frame (FUN_01343bb0 by
 * its inverse), laid flat (y 0) and made of unit length lane by lane against
 * this file's VECTOR_EPSILON (zero where the length is under it), then the
 * angles of the arc from this file's VECTOR_Z to it (FUN_0134ab60): their y;
 * 0 when the flat length is not above 1e-5. Called by FUN_004282a0 and the
 * units from 0x733dc0 to 0x75f390. */
// NONMATCHING: 25/126 single-file, 517 bytes for 554 (round 1577C, 6 compiles), frame 0x88 as the base's.
// Held: the two negated copies, the flat length's rsqrt form, the zero vector kept in memory (a
// Vector4, `vmovaps` of zero) and each picked lane read through a pointer, the splat a local of
// divideLanes (its slot free once it returns; clang 3.7.1 starts a lifetime only for a local variable
// or a call's sret slot, CGDecl.cpp:978 and CGCall.cpp:3149, so a splat passed as a temporary kept its
// own slot, frame 0x98). Left: (1) the arc's copy: the base reads it
// as two qwords and stores four dwords; here `vmovaps` (the four-float constructor of cookbook 23900
// is vectorised here). Measured (compiles 2 to 5): the arc as a value of an integer-class type (a
// union of four floats and four words) passed by value to an inline helper that copies it gives the
// base's two qwords and four dwords and the base's separate arc slot (539 bytes, 27/126); it was
// written by casting the arc's address for FUN_00208b90, so it is not kept. Lead: the arc's own type
// is that value (tlg_game_mover0059d4e0.h's Object0020d4b0, FUN_00208b90 its constructor), a header
// change of its own. (2) lane 0's divisor is a value select in the base (`vcmpltss; vblendvps` with
// VECTOR_ONE.x loaded early, `lea rcx` of VECTOR_ONE kept for lanes 2 and 3); here its address is
// picked like the other lanes (the DAG folds a select of two loads back into a load of the select;
// why lane 0 escapes it in the base is not traced). (3) the slots' order.
float FUN_0075cee0(const Float4A &rotation, const Float4A &direction) /* derived name */
{
    Float4A local;
    FUN_01343bb0(&local, Float4A(-direction.x, -direction.y, -direction.z, direction.w),
                 Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
    /* laid flat (y 0) and made of unit length lane by lane against
     * VECTOR_EPSILON: zero where the flat length is under it */
    const float length = sqrtf(local.x * local.x + local.z * local.z);
    const Vector4 &epsilon = VECTOR_EPSILON;
    bool small[4];
    for (int k = 0; k < 4; ++k)
        small[k] = length < (&lane(epsilon.v, 0))[k];
    const Float4Data flat = {local.x, 0.0f, local.z, local.w};
    Float4Data unit;
    divideLanes(unit, flat, small, length);
    const Vector4 zero;
    const Float4Data &none = reinterpret_cast<const Float4Data &>(zero);
    for (int k = 0; k < 3; ++k)
        (&local.x)[k] = (&(small[k] ? none : unit).x)[k];
    if (!(length > VECTOR_EPSILON_VALUE))
        return 0.0f;
    const Object0020d4b0 arc(VECTOR_Z.floats(), local);
    const Float4A turn(arc.rotation.xyzw.x, arc.rotation.xyzw.y, arc.rotation.xyzw.z,
                       arc.rotation.xyzw.w);
    Float4A angles;
    FUN_0134ab60(&angles, &turn);
    return angles.y;
}

/* derived names: FUN_0075cc60: the point of the way from `from` to `to` nearest to the point at x, y
 * and z, and how far that point stands off it. The point is three floats: each stands in a register
 * of its own at the calls (0x758ea0 to 0x758ea9, 0x758eba to 0x758ec5) and in the body (0x75cca0 to
 * 0x75ccac). Each answer is optional: its pointer is tested ahead of its store (0x75cdf3, 0x75ce6f),
 * and FUN_00758e20 asks for the distance alone (0x758e6c) and for the point alone (0x758ecf). The
 * way's direction is made of unit length, this file's VECTOR_Z where the ends are closer than its
 * VECTOR_EPSILON (0x75cd33 to 0x75cdfe); the point's own way along it is held between nothing and the
 * way's length (0x75ce31 to 0x75ce3b), and the point found keeps the first end's w (0x75ce5b) */
void FUN_0075cc60(const Float4A &from, const Float4A &to, float x, float y, float z,
                  Float4A *nearest, float *distance) /* derived name */
{
    /* made ahead of the ends' difference (0x75cca0 and 0x75cca4, 0x75ccc6), the first end's lanes
     * read together (0x75cc81 to 0x75cc8a); read behind the way's direction (0x75ce14) */
    const Float4 offset = Float4(x, y, z, 0.0f) - from.unaligned();
    const Float4A difference = to - from;
    const Float4A direction = normalizedOr(difference, Float4A(VECTOR_Z));
    const float along =
        clampBetween(direction.x * offset.x + direction.y * offset.y + direction.z * offset.z, 0.0f,
                     lengthOf(difference));
    const Float4A reached = from + direction * along;
    /* made ahead of both answers' tests: its root is held against the zero of the clamp (0x75ce2c,
     * 0x75ceb4) */
    const float apartX = reached.x - x;
    const float apartY = reached.y - y;
    const float apartZ = reached.z - z;
    const float apart = sqrtf(apartX * apartX + apartY * apartY + apartZ * apartZ);
    if (nearest)
        *nearest = reached;
    if (distance)
        *distance = apart;
}

/* derived names: where a direction lies for a rotation, in seven sectors: 6 within `above` degrees of
 * its y axis, 7 beyond `below` degrees of it; else by its heading seen from the rotation
 * (FUN_0075cee0): 1 within `ahead` degrees, 2 and 3 beyond `behind` (2 where the heading is above 0),
 * 4 and 5 between the two. Each limit is held between 0 and 180, the wider of a pair never under the
 * narrower (0x75f6d0, 0x75f794). A direction too short to be made of unit length is the rotation's
 * z axis (0x75f541 to 0x75f594). That axis is a call when the unit is compiled and the y axis is not:
 * the squared length is divided into 1 for each (0x75f431, 0x75f607), and the second's three lanes are
 * summed under one factor */
// NONMATCHING: 1,101 bytes for 1,101, 178 of 232 instructions aligned (round 2844S). Equal but for
// slots up to 0x75f65b; left: the narrower limit of each pair is the one kept in memory in the base
// (0x75f69e to 0x75f6a4, 0x75f76b to 0x75f771), the wider one here.
int FUN_0075f390(const Float4A &rotation, const Float4A &direction, float ahead, float behind,
                 float above, float below) /* derived name */
{
    const Float4A unit = normalizedOr(direction, rotationFront(rotation));
    const Float4A up = upOf(rotation);
    const float cosine = up.x * unit.x + up.y * unit.y + up.z * unit.z;
    const float angle = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f;
    above = clampTo(above, 0.0f, 180.0f);
    if (angle < above)
        return 6;
    below = std::max(above, clampTo(below, 0.0f, 180.0f));
    if (angle > below)
        return 7;
    const float heading = FUN_0075cee0(rotation, Float4A(-unit.x, -unit.y, -unit.z, unit.w));
    const float turn = fabsf(heading);
    ahead = clampTo(ahead, 0.0f, 180.0f);
    if (turn < ahead)
        return 1;
    behind = std::max(ahead, clampTo(behind, 0.0f, 180.0f));
    if (turn > behind)
        return heading > 0.0f ? 2 : 3;
    return heading > 0.0f ? 4 : 5;
}
