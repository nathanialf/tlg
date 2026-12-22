/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aim010c25d0.h"

/* derived names: a rotation turned about an axis by a direction in the plane
 * across it (tlg_game_aim010c25d0.h) */
/* kept out of line (NOINLINE, D106): the base calls it at all 8 sites in 7 functions (xref.py: 0xfa730c,
 * 0xfe1987, 0xff1245, 0x1012f1a, 0x1012f6f, 0x11751c7, 0x1239e4c, 0x125d915) and holds no inlined copy of its
 * body: a copy would call FUN_00fbd3b0, and of that function's 58 callers none but this one holds more than
 * 0.13 of its instruction 5-grams; without the mark this build inlines it into FUN_01174f80 and
 * FUN_00fe1740 (868 bytes for 805) */
NOINLINE void FUN_00fbd0c0(Float4A *rotation, int axis, Float4 *turn) /* derived name */
{
    const float lengthSquared = turn->x * turn->x + turn->y * turn->y;
    if (fabsf(lengthSquared) > 1e-10f) {
        const float inverse = lengthSquared >= 1e-30f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        turn->z = turn->y * inverse;
        turn->w = turn->x * inverse;
        FUN_00fbd3b0(rotation, turn->z, turn->w, axis);
        turn->x = inverse * lengthSquared;
        turn->y = 0.0f;
    } else {
        turn->z = 0.0f;
        turn->w = 1.0f;
    }
}
