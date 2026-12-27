/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ad480.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: the rotation at +0x130 interpolated toward the identity by
 * the fraction at +0x124, the identity taken on the rotation's side (its sign
 * from w): a spherical interpolation while the cosine is under 0.95 (the arc
 * cosine clamped to [-1, 1], the sines over sqrt(1 - c * c)), else a linear
 * one with the identity's sign taken again from the dot product, normalised,
 * the identity when its squared length is 1e-10 or less. Ten calls, from
 * FUN_007851f0, FUN_00786cb0 and FUN_0078b820. */
void FUN_00785910(Float4 *out, const Object016ad480 *self) /* derived name */
{
    *out = slerp(self->unknown130, Float4A(0.0f, 0.0f, 0.0f, 1.0f), self->unknown124);
}
