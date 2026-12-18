/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: a rotation turned in place by another before it: the
 * product turn * rotation (FUN_013439c0's body, the lanes in its order),
 * stored back whole with `vmovaps` and the rotation returned. Called and
 * never inlined in the base: defined over its own parameter types,
 * leaf_01403320.cpp's declaration is of another name. The turn is a
 * rotation of the same type: its callers hand it a frame's own rotation in
 * place (0x1400850, 0x13e6495), a joint's turn written by FUN_01401f60, or
 * a conjugate built in a 16-byte aligned slot (0x13e74e4). */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it, and 1 draft (round 513D:
 * cause not found; not its address range, its callers' count, its cost or its unit: a single
 * block, cost 165 under the link's threshold of 393 with its bonuses, and with it outside the
 * module every row holds) */
NOINLINE Float4A *FUN_013cf1d0(Float4A *self, const Float4A &turn) /* derived name */
{
    Float4A &rotation = *self;
    const Float4A &a = turn;
    const Float4A &b = rotation;
    rotation = Float4A(a.x * b.w + a.w * b.x - a.z * b.y + a.y * b.z,
                       a.y * b.w + a.z * b.x + a.w * b.y - a.x * b.z,
                       a.z * b.w - a.y * b.x + a.x * b.y + a.w * b.z,
                       a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z);
    return self;
}
