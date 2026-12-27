/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a rotation's angles in degrees, written through the first
 * argument (no hidden return: the base ends without `mov rax, rdi`): the
 * bank about x, the heading about y and the attitude about z of the
 * quaternion, scaled by its squared length; at the poles (the test within
 * 0.00001 of half the length) the heading is twice the angle of (x, w) and
 * the attitude a quarter turn, the bank 0. The w written is 0. Called by
 * LuaBindings::QuatToEuler (leaf_00e7ffa0.cpp), FUN_00e72510, FUN_007517d0
 * and FUN_00c09230. The lanes are read from the argument at each use; the
 * two functions called are pure, so each is one load (0x134ab69 to 0x134ab77). */
void FUN_0134ab60(Float4A *angles, const Float4A *rotation) /* derived name */
{
    const float xx = rotation->x * rotation->x;
    const float yy = rotation->y * rotation->y;
    const float zz = rotation->z * rotation->z;
    const float ww = rotation->w * rotation->w;
    const float unit = xx + yy + zz + ww;
    const float test = rotation->x * rotation->y + rotation->z * rotation->w;
    float bank;
    float heading;
    float attitude;
    if (test > 0.49999f * unit) {
        bank = 0.0f;
        heading = 2.0f * atan2f(rotation->x, rotation->w);
        attitude = 3.14159265f / 2.0f;
    } else if (test < -0.49999f * unit) {
        bank = 0.0f;
        heading = -2.0f * atan2f(rotation->x, rotation->w);
        attitude = -3.14159265f / 2.0f;
    } else {
        bank = atan2f(2.0f * (rotation->w * rotation->x - rotation->y * rotation->z),
                      yy - xx - zz + ww);
        heading = atan2f(2.0f * (rotation->y * rotation->w - rotation->x * rotation->z),
                         xx - yy - zz + ww);
        const float sine = 2.0f * test / unit;
        attitude = asinf(sine < -1.0f ? -1.0f : (sine < 1.0f ? sine : 1.0f));
    }
    const float degrees = 180.0f / 3.14159265f;
    angles->x = bank * degrees;
    angles->y = heading * degrees;
    angles->z = attitude * degrees;
    angles->w = 0.0f;
}
