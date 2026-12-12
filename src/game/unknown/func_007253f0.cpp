/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: FUN_007253f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5816dd0(D_15cb5dd, false);
Name D_5816dd4(D_15cb5e6, false);

/* derived names: sets the drawer's segment, colour and kind (1418 bytes,
 * not written): the kind kept at +0x1c0, the counted object swapped into
 * +0x1c8. The drawer is a camera's Object016cb318 (one of two in
 * FUN_00719c40's object, +0x2700 and +0x2900), its sphere at +0x1e0
 * (tlg_game_object0135e680.h) */
void FUN_0135ead0(Object016cb318 *drawer, const Float4 &from, const Float4 &to,
                  const Float4 &colour, int kind, void *owner, int unknown,
                  int unknown2); /* derived name */

/* derived names: what FUN_00725d60 is handed third: the angle up may lean
 * by before it is turned back, at +0xe0 */
struct Limits00725d60 { /* derived name */
    u8 unknown0[0xe0];
    float lean; /* +0xe0 */
};

/* derived names: the turn that brings this file's VECTOR_Y, seen from the
 * rotation (turned by its inverse), back to within the lean of up: none
 * (VECTOR_W) when it is already up, else the arc from up to it less the
 * lean, kept to [0, 180] degrees (called by FUN_00719c40 and FUN_007204d0) */
// NONMATCHING: 32/98, 389 bytes for 411 (three compiles; landed: both copies to
// `out` built as a Float4 first, the products local by VECTOR_Y). Left: (a) the dot product
// rewritten y + (x + z) by the MachineCombiner where the base keeps (y + x) + z (cookbook
// 3265's class); (b) the arc's copy into the Float4A handed to FUN_0134bb20 is one `vmovaps`
// here, two 64-bit loads and four 32-bit stores in the base (as leaf_0059d4e0.cpp's header
// note has it at 0x5a5f0a); passing arc.rotation straight (a temporary) drops the copy.
void FUN_00725d60(Float4 *out, const Float4 *rotation,
                  const Limits00725d60 *limits) /* derived name */
{
    *out = Float4(reinterpret_cast<const Float4Data &>(VECTOR_W));
    const Float4A up(reinterpret_cast<const Float4Data &>(VECTOR_Y));
    const Float4A inverse(-rotation->x, -rotation->y, -rotation->z, rotation->w);
    Float4A local;
    FUN_01343bb0(&local, up, inverse);
    const Vector4 &y = VECTOR_Y;
    if (lane(y.v, 0) * local.x + lane(y.v, 1) * local.y + lane(y.v, 2) * local.z >= 1.0f)
        return;
    Object0020d4b0 arc;
    FUN_00208b90(&arc, lane(y.v, 0), lane(y.v, 1), lane(y.v, 2), local.x, local.y, local.z);
    const Float4A turn(arc.rotation);
    Float4A axis;
    float angle = FUN_0134bb20(turn, axis) - limits->lean;
    angle = angle < 0.0f ? 0.0f : (angle < 180.0f ? angle : 180.0f);
    Object00206a90 back;
    FUN_00206950(&back, axis.x, axis.y, axis.z, angle);
    *out = Float4(back.rotation);
}

/* derived names: the segment from `from` to `to` drawn with each end pulled
 * in by the shape's radius along it, in this file's VECTOR_W (called twice
 * by FUN_00719c40) */
// NONMATCHING: 29/81, 335 bytes both (two compiles): the squared length is rewritten
// (xx + zz) + yy by the MachineCombiner where the base keeps (yy + xx) + zz (cookbook 3265:
// the sum's first use is the load-folded add of the epsilon); the loads, the products and the
// stores follow it. With the reciprocal computed before the test (a select) the sum is the
// base's, but CodeGenPrepare turns the select into a branch and sinks the one-use divide
// (CodeGenPrepare.cpp 3.7.1:3857 sinkSelectOperand), so the divide stays a vdivss of the sqrt
// estimate (363 bytes). Lead: a form that keeps the select (a compare or a divide with a second
// use) so the rsqrt is made in the entry block and sunk by MachineSink; FUN_00ff5f20's open class.
void FUN_00725f00(Object016cb318 *drawer, const Float4 *from, const Float4 *to, int kind,
                  void *owner) /* derived name */
{
    const float dx = to->x - from->x;
    const float dy = to->y - from->y;
    const float dz = to->z - from->z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    float scale = 0.0f;
    if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
        scale = 1.0f / sqrtf(lengthSquared);
    const float radius = drawer->radius();
    const float ox = scale * dx * radius;
    const float oy = scale * dy * radius;
    const float oz = scale * dz * radius;
    FUN_0135ead0(drawer, Float4(from->x + ox, from->y + oy, from->z + oz, from->w),
                 Float4(to->x - ox, to->y - oy, to->z - oz, to->w),
                 Float4(reinterpret_cast<const Float4Data &>(VECTOR_W)), kind, owner, 0, 0);
}
