/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_segment0135ead0.h"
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
// NONMATCHING: 414 bytes for 411: every instruction of the base's and one more, `mov rax, rbx`, the
// result's address handed back. The base's is local (inferred) to the file of its two callers, FUN_00719c40
// (0x71c448) and FUN_007204d0 (0x723e8b), which hand the result on as an operand of a product; the link drops
// that copy there. It waits for one of them to be written (round 2486F).
Float4 FUN_00725d60(const Float4 *rotation, const Limits00725d60 *limits) /* derived name */
{
    Float4 out;
    out = Float4(VECTOR_W);
    Float4A local;
    FUN_01343bb0(&local, Float4A(VECTOR_Y),
                 Float4A(-rotation->x, -rotation->y, -rotation->z, rotation->w));
    const Vector4 &y = VECTOR_Y;
    const float dot = lane(y.v, 0) * local.x + lane(y.v, 1) * local.y + lane(y.v, 2) * local.z;
    if (dot >= 1.0f)
        return out;
    const Float4A turn(Object0020d4b0(y.floats(), local).rotation.xyzw);
    Float4A axis;
    float angle = FUN_0134bb20(turn, axis) - limits->lean;
    angle = angle < 0.0f ? 0.0f : (angle < 180.0f ? angle : 180.0f);
    Object00206a90 back;
    FUN_00206950(&back, axis.x, axis.y, axis.z, angle);
    out = Float4(back.rotation);
    return out;
}

/* derived names: the segment from `from` to `to` set with each end pulled in
 * by the shape's radius along it, with its owner (called twice by
 * FUN_00719c40) */
void FUN_00725f00(Object016cb318 *drawer, const Float4 *from, const Float4 *to, int kind,
                  void *owner) /* derived name */
{
    const float x = from->x;
    const float y = from->y;
    const float z = from->z;
    const float dx = to->x - x;
    const float dy = to->y - y;
    const float dz = to->z - z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    const float scale =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4 direction(scale * dx, scale * dy, scale * dz, to->w);
    const float radius = drawer->radius();
    const float ox = direction.x * radius;
    const float oy = direction.y * radius;
    const float oz = direction.z * radius;
    setSegment(drawer, Float4A(from->x + ox, from->y + oy, from->z + oz, from->w),
               Float4A(to->x - ox, to->y - oy, to->z - oz, to->w), kind, owner, 0);
}

/* derived names: the same without an owner, the last int the caller's
 * (called twice by FUN_00719c40, once by FUN_00742080). It reads this
 * file's VECTOR_W, 0x5816ca0 */
void FUN_01367e50(Object016cb318 *drawer, const Float4 *from, const Float4 *to, int kind,
                  int unknown2) /* derived name */
{
    const float x = from->x;
    const float y = from->y;
    const float z = from->z;
    const float dx = to->x - x;
    const float dy = to->y - y;
    const float dz = to->z - z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    const float scale =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4 direction(scale * dx, scale * dy, scale * dz, to->w);
    const float radius = drawer->radius();
    const float ox = direction.x * radius;
    const float oy = direction.y * radius;
    const float oz = direction.z * radius;
    setSegment(drawer, Float4A(from->x + ox, from->y + oy, from->z + oz, from->w),
               Float4A(to->x - ox, to->y - oy, to->z - oz, to->w), kind, 0, unknown2);
}
