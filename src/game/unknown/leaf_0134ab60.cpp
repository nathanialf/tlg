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
 * and FUN_00c09230. */
// NONMATCHING: registers and spill slots only (431 bytes, the base's; round 1209D, 2 compiles):
// y and w loaded into xmm6 and xmm4 (the base's xmm4 and xmm6), x*x and y*y in each other's
// registers, and the general arm's spills in other slots (the test at -0xc, the base's -0x10);
// every instruction and operand order is the base's.
void FUN_0134ab60(Float4A *angles, const Float4A *rotation) /* derived name */
{
    const float x = rotation->x;
    const float y = rotation->y;
    const float z = rotation->z;
    const float w = rotation->w;
    const float xx = x * x;
    const float yy = y * y;
    const float zz = z * z;
    const float ww = w * w;
    const float unit = xx + yy + zz + ww;
    const float test = x * y + z * w;
    float bank;
    float heading;
    float attitude;
    if (test > 0.49999f * unit) {
        bank = 0.0f;
        heading = 2.0f * atan2f(x, w);
        attitude = 3.14159265f / 2.0f;
    } else if (test < -0.49999f * unit) {
        bank = 0.0f;
        heading = -2.0f * atan2f(x, w);
        attitude = -3.14159265f / 2.0f;
    } else {
        bank = atan2f(2.0f * (w * x - y * z), yy - xx - zz + ww);
        heading = atan2f(2.0f * (y * w - x * z), xx - yy - zz + ww);
        const float sine = 2.0f * test / unit;
        attitude = asinf(sine < -1.0f ? -1.0f : (sine < 1.0f ? sine : 1.0f));
    }
    const float degrees = 180.0f / 3.14159265f;
    angles->x = bank * degrees;
    angles->y = heading * degrees;
    angles->z = attitude * degrees;
    angles->w = 0.0f;
}
