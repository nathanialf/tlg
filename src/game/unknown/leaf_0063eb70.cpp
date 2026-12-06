/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_libc.h"

struct Object0063eb70; /* derived name */

/* derived names: the object's own two angles (its x and y; 0x607 bytes,
 * not written) and its rotation (0x34e bytes, not written), each returned
 * through the hidden pointer */
Float4A FUN_0063f860(Object0063eb70 *self); /* derived name */
Float4A FUN_0063d430(Object0063eb70 *self); /* derived name */

/* derived names: a point turned by a rotation (leaf_01343bb0.cpp) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived names: the direction two angles in radians give (the first about
 * the X axis, the second about the Y axis: sin(y)cos(x), sin(-x),
 * cos(y)cos(x)), turned by the object's rotation and written to `out`; the angles are the
 * argument's, or the object's own (FUN_0063f860) when none is given. */
// NONMATCHING: equal single-unit (round 1216E); class K: the link inlines FUN_01343bb0 (the
// out-pointer form this file declares) into it where the base calls it (round 865B's prediction)
void FUN_0063eb70(Float4A *out, Object0063eb70 *self, const Float4A *angles) /* derived name */
{
    Float4A own;
    if (angles)
        own = *angles;
    else
        own = FUN_0063f860(self);
    float pitch = own.x;
    float yaw = own.y;
    float c = cosf(pitch);
    Float4A direction(sinf(yaw) * c, sinf(-pitch), cosf(yaw) * c, 0.0f);
    FUN_01343bb0(out, direction, FUN_0063d430(self));
}
