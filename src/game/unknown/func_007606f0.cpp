/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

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
    const Float4A divisor(by, by, by, by);
    const Float4Data &lanes = reinterpret_cast<const Float4Data &>(divisor);
    const Float4Data &one = reinterpret_cast<const Float4Data &>(VECTOR_ONE);
    for (int k = 0; k < 4; ++k)
        (&out.x)[k] = (&value.x)[k] / (&(flags[k] ? one : lanes).x)[k];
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
    const Float4Data &epsilon = reinterpret_cast<const Float4Data &>(VECTOR_EPSILON);
    bool small[4];
    for (int k = 0; k < 4; ++k)
        small[k] = length < (&epsilon.x)[k];
    const Float4Data flat = {local.x, 0.0f, local.z, local.w};
    Float4Data unit;
    divideLanes(unit, flat, small, length);
    const Vector4 zero;
    const Float4Data &none = reinterpret_cast<const Float4Data &>(zero);
    for (int k = 0; k < 3; ++k)
        (&local.x)[k] = (&(small[k] ? none : unit).x)[k];
    if (!(length > VECTOR_EPSILON_VALUE))
        return 0.0f;
    const Float4Data &z = reinterpret_cast<const Float4Data &>(VECTOR_Z);
    Object0020d4b0 arc;
    FUN_00208b90(&arc, z.x, z.y, z.z, local.x, local.y, local.z);
    const Float4A turn(arc.rotation.x, arc.rotation.y, arc.rotation.z, arc.rotation.w);
    Float4A angles;
    FUN_0134ab60(&angles, &turn);
    return angles.y;
}
