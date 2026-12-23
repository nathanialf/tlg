/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_quaternion.h"

/* derived names: the quaternion of a rotation by an angle in degrees about
 * the Z axis: half the angle in radians (times pi/360), its sine in the
 * Z lane and its cosine in w, zeros elsewhere. Reached only through
 * FUN_013707d0's `jmp` (0x13707d0). Kept out of line (NOINLINE): the
 * base's one site is that jump, FUN_013707d0 holds no copy of the body, and
 * no other function holds one (twin24.py: none at 0.70 or more but its two
 * sibling bodies); FUN_0134bc00, the same body about Y, is taken into its
 * caller without the mark (measured there, not here). */
NOINLINE void FUN_013707e0(Quaternion *out, float degrees) /* derived name */
{
    const float half = degrees * 0.0087266462f;
    const float s = sinf(half);
    const float c = cosf(half);
    out->xyzw.x = 0.0f;
    out->xyzw.y = 0.0f;
    out->xyzw.z = s;
    out->xyzw.w = c;
}
