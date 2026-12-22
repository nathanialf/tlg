/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"

/* derived names: four floats eased toward a target over a time step at a
 * damping of 0.975 a sixtieth of a second: the share of the value kept is
 * 1 - 0.975 for each whole sixtieth of the step, then made smaller in
 * proportion for the part of a sixtieth left; the value becomes that share
 * of itself plus the rest of the target (the caller at 0x118f4f3 passes the
 * frame's step, +0x14 of the record at +0x10). The value is scaled in place
 * first (0x1191036), then the target's part, made whole, is added to it
 * (0x1191069). The time left is a local of its own, declared after the share
 * (the step's product comes first, 0x1191018). */
void FUN_01190fd0(Float4A *value, const Float4 *target, float step) /* derived name */
{
    const float frame = 1.0f / 60.0f;
    const float damping = 0.975f;
    float kept = 1.0f;
    float left = step;
    while (left > frame) {
        kept *= 1.0f - damping;
        left -= frame;
    }
    kept -= damping * (left / frame) * kept;
    value->x *= kept;
    value->y *= kept;
    value->z *= kept;
    value->w *= kept;
    const float rest = 1.0f - kept;
    const Float4 part(target->x * rest, target->y * rest, target->z * rest, target->w * rest);
    *value = Float4A(value->x + part.x, value->y + part.y, value->z + part.z, value->w + part.w);
}
