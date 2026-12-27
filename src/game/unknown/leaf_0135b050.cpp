/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_localframe.h"
#include "tlg_types.h"
#include "tlg_math.h"

void FUN_00315a10(Float4A *out, const Float4A &rotation, float x, float y,
                  float z); /* derived name */

/* derived names: a point turned in place by the inverse of the rotation at
 * the first argument (its x, y and z negated into a temporary of the
 * call, w kept: the temporary below the result's slot, which the call
 * makes first), through FUN_00315a10 as FUN_0134b990 turns it, and
 * returned. Called and never inlined in the base: defined over its own
 * parameter types, leaf_00ff5c30.cpp's declaration is of another name. */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it, and 1 draft (round 513D:
 * cause not found; not its address range, its callers' count, its cost or its unit: a single
 * block, cost 85 under the link's threshold of 262 with its bonuses, and with it outside the
 * module every row holds) */
NOINLINE Float4A *FUN_0135b050(const Quaternion *rotation, Float4A *point) /* derived name */
{
    Float4A turned;
    FUN_00315a10(&turned,
                 Float4A(-rotation->xyzw.x, -rotation->xyzw.y, -rotation->xyzw.z, rotation->xyzw.w),
                 point->x, point->y, point->z);
    *point = turned;
    return point;
}

/* its file a derived placing: the base holds no copy of its own */
Frame016c1128 localOf(const Frame016c1128 &frame, const Frame016c1128 &parent) /* derived name */
{
    Frame016c1128 local = offsetFrom(frame, parent.unknown0);
    FUN_0135b050(&parent.unknown10, &local.unknown0);
    FUN_013cf1d0(&local.unknown10.xyzw, Float4A(-parent.unknown10.xyzw.x, -parent.unknown10.xyzw.y,
                                                -parent.unknown10.xyzw.z, parent.unknown10.xyzw.w));
    return local;
}
