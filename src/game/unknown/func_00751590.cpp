/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_libc.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00751590 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 4 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_58172e0(D_15cb5dd, false);
Name D_58172e4(D_15cb5e6, false);
Name D_58172e8(D_15c627c);
Name D_58172ec(D_15c62a5);

/* derived names: a rotation with its axis reversed (x, y and z negated, w
 * copied as it is) */
static inline Float4A conjugate(const Float4A &q) /* derived name */
{
    return Float4A(-q.x, -q.y, -q.z, q.w);
}

static const float EPSILON = 1e-5f; /* derived name */

/* derived names: a point turned by a rotation (leaf_01343bb0.cpp) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived names: the rotation that turns one direction into another
 * (leaf_00208b90.cpp), written into a rotation as leaf_00e7fe30.cpp's */
void FUN_00208b90(Float4A *rotation, float ax, float ay, float az, float bx, float by,
                  float bz); /* derived name */

/* derived name: a rotation's angles */
void FUN_0134ab60(Float4A *angles, const Float4A *rotation); /* derived name */

/* derived names: the heading of a direction seen from a rotation: the
 * direction made unit length (zero where its squared length is no more than
 * the epsilon squared, its w kept), turned back by the rotation, then the
 * turn from this file's z axis to it on the ground plane; the y of that
 * turn's angles */
// NONMATCHING: 55/78 single-unit, 327 bytes as the base's (round 1183C, 3 compiles): the squared length is
// rewritten y*y + (x*x + z*z) by the MachineCombiner (cookbook 3265: the base's first use of the sum is the
// reciprocal square root made in the entry block; with `1.0f / sqrtf` above the test the select keeps it there but
// the FSQRT is combined before the FDIV, a sqrt estimate and a vdivss; round 1218D measured why: with the inverse
// computed before the test the sum stays the base's chain and the products read scale * x (Reassociate's rank of a
// select in the entry block), but CodeGenPrepare.cpp:3975-3980 moves only the one-use fdiv into select.true.sink,
// so the sqrt is in another block's DAG: 352 bytes; the base's arm needs the fdiv and the sqrt in one DAG with the
// select still a branch: a second use of the compare (LowerSELECT's Cond->hasOneUse, CMOV pseudo, MachineSink)
// is the open lead), the z lane's product `z * scale`, the
// result's x and z read after the z axis's lanes (the base reads them first), and the turn's slot below its copy's
float FUN_007517d0(const Float4A &direction, const Float4A &rotation) /* derived name */
{
    const float lengthSquared =
        direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
    const float scale =
        lengthSquared - EPSILON * EPSILON > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    Float4A local;
    FUN_01343bb0(
        &local, Float4A(scale * direction.x, scale * direction.y, scale * direction.z, direction.w),
        conjugate(rotation));
    const Float4A &axis = reinterpret_cast<const Float4A &>(VECTOR_Z);
    Float4A turn;
    FUN_00208b90(&turn, axis.x, axis.y, axis.z, local.x, 0.0f, local.z);
    const Float4A turned(turn);
    Float4A angles;
    FUN_0134ab60(&angles, &turned);
    return angles.y;
}
