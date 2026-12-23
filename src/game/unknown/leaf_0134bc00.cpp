/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_quaternion.h"

/* derived names: the quaternion of a rotation by an angle in degrees about
 * the Y axis: half the angle in radians (times pi/360), its sine in the
 * Y lane and its cosine in w, zeros elsewhere. Reached only through
 * FUN_0134b900's `jmp` (0x134b900). Kept out of line (NOINLINE): the
 * base's one site is that jump, FUN_0134b900 holds no copy of the body, and
 * no other function holds one (twin24.py: none at 0.70 or more but its two
 * sibling bodies); without the mark this build takes the body into
 * FUN_0134b900 (88 bytes for the base's 5, round 1826F mini). */
NOINLINE void FUN_0134bc00(Quaternion *out, float degrees) /* derived name */
{
    const float half = degrees * 0.0087266462f;
    const float s = sinf(half);
    const float c = cosf(half);
    out->xyzw.x = 0.0f;
    out->xyzw.y = s;
    out->xyzw.z = 0.0f;
    out->xyzw.w = c;
}
