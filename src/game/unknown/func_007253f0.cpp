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
// NONMATCHING: 77/98, 411 bytes as the base's (round 2110S): every slot, copy and call the base's. Left: the dot
// product, rewritten y + (x + z) by the MachineCombiner where the base keeps (y + x) + z (cookbook 3265: the
// sum's first use here is the compare with its constant folded in).
void FUN_00725d60(Float4 *out, const Float4 *rotation,
                  const Limits00725d60 *limits) /* derived name */
{
    *out = Float4(VECTOR_W);
    Float4A local;
    FUN_01343bb0(&local, Float4A(VECTOR_Y),
                 Float4A(-rotation->x, -rotation->y, -rotation->z, rotation->w));
    const Vector4 &y = VECTOR_Y;
    const float dot = lane(y.v, 0) * local.x + lane(y.v, 1) * local.y + lane(y.v, 2) * local.z;
    if (dot >= 1.0f)
        return;
    const Float4A turn(
        Object0020d4b0(lane(y.v, 0), lane(y.v, 1), lane(y.v, 2), local.x, local.y, local.z)
            .rotation.xyzw);
    Float4A axis;
    float angle = FUN_0134bb20(turn, axis) - limits->lean;
    angle = angle < 0.0f ? 0.0f : (angle < 180.0f ? angle : 180.0f);
    Object00206a90 back;
    FUN_00206950(&back, axis.x, axis.y, axis.z, angle);
    *out = Float4(back.rotation);
}

/* derived name: a constant's four lanes stored to an aligned vector first,
 * then handed over as plain floats (tlg_game_rotation.h's setLanes, by
 * value: both 64-bit halves read, then the four stores, 0x725fee and
 * 0x726011) */
static inline Float4 storedLanes(const Vector4 &src) /* derived name */
{
    const Float4A value(src);
    return Float4(value.x, value.y, value.z, value.w);
}

/* derived name: the drawer's segment set in this file's VECTOR_W (its slot
 * lies above the two ends', which the caller makes) */
static inline void setSegment(Object016cb318 *drawer, const Float4 &from, const Float4 &to,
                              int kind, void *owner, int unknown2) /* derived name */
{
    FUN_0135ead0(drawer, from, to, storedLanes(VECTOR_W), kind, owner, 0, unknown2);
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
    setSegment(drawer, Float4(from->x + ox, from->y + oy, from->z + oz, from->w),
               Float4(to->x - ox, to->y - oy, to->z - oz, to->w), kind, owner, 0);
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
    setSegment(drawer, Float4(from->x + ox, from->y + oy, from->z + oz, from->w),
               Float4(to->x - ox, to->y - oy, to->z - oz, to->w), kind, 0, unknown2);
}
