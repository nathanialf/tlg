/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ad480.h"
#include "tlg_libc.h"

/* derived names: the rotation at +0x130 interpolated toward the identity by
 * the fraction at +0x124, the identity taken on the rotation's side (its sign
 * from w): a spherical interpolation while the cosine is under 0.95 (the arc
 * cosine clamped to [-1, 1], the sines over sqrt(1 - c * c)), else a linear
 * one with the identity's sign taken again from the dot product, normalised,
 * the identity when its squared length is 1e-10 or less. Ten calls, from
 * FUN_007851f0, FUN_00786cb0 and FUN_0078b820. */
// NONMATCHING: 554 bytes against 558 single-unit (5 compiles). The spherical product reads the
// rotation again through self (the base's `vmulps xmm2, xmm2, [rbx+0x130]`) and now equals the
// base from there to the linear branch. Left, registers and scheduling: the identity's x lanes
// and w lane take xmm6 and xmm5 where the base has xmm5 and xmm6, so in the linear branch the
// conditional negation is a branch for w and a blend for x (the base: branch for x, blend for
// w); the base also computes the w-sign table index (`sbb`) before a second compare of w with 0.
void FUN_00785910(Float4 *out, const Object016ad480 *self) /* derived name */
{
    const Float4 from = self->unknown130;
    const float t = self->unknown124;
    Float4 to(0.0f, 0.0f, 0.0f, 1.0f);
    float cosine = from.x * to.x + from.y * to.y + from.z * to.z + from.w * to.w;
    if (cosine < 0.0f) {
        cosine = -cosine;
        to = Float4(-to.x, -to.y, -to.z, -to.w);
    }
    if (cosine < 0.95f) {
        const float angle = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f));
        const float inverse = 1.0f / sqrtf(1.0f - cosine * cosine);
        const float a = sinf((1.0f - t) * angle) * inverse;
        const float b = sinf(t * angle) * inverse;
        const Float4 &rotation = self->unknown130;
        *out = Float4(rotation.x * a + to.x * b, rotation.y * a + to.y * b,
                      rotation.z * a + to.z * b, rotation.w * a + to.w * b);
        return;
    }
    if (from.x * to.x + from.y * to.y + from.z * to.z + from.w * to.w < 0.0f)
        to = Float4(-to.x, -to.y, -to.z, -to.w);
    const Float4 result(from.x + (to.x - from.x) * t, from.y + (to.y - from.y) * t,
                        from.z + (to.z - from.z) * t, from.w + (to.w - from.w) * t);
    const float length =
        result.x * result.x + result.y * result.y + result.z * result.z + result.w * result.w;
    if (length > 1e-10f) {
        const float scale = 1.0f / sqrtf(length);
        *out = Float4(result.x * scale, result.y * scale, result.z * scale, result.w * scale);
        return;
    }
    *out = Float4(0.0f, 0.0f, 0.0f, 1.0f);
}
