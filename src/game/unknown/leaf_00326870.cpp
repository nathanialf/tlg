/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the identity rotation and three unit axes, objects of the
 * game set by a static initialiser (their content not claimed) */
extern Float4 D_57cd9f0;
extern Float4 D_57cda00;
extern Float4 D_57cda90;
extern Float4 D_57cdaa0;

/* derived names: the shortest rotation that turns the direction `from`
 * into the direction `to`, as a quaternion (x, y, z, w): the cross product
 * with w the product of the lengths plus the dot product, normalised; the
 * identity when that is too short to normalise; for opposite directions
 * (the cosine within 1e-5 of -1) a half turn about the cross product of
 * `from` with the axis of its smallest component (D_57cda90 for x,
 * D_57cda00 for y, D_57cdaa0 for z). */
// NONMATCHING: 28/125, 588 bytes for 561 (two compiles). The axis choice is
// three branches in the base, one shared block for z (0x326a0c), the axis
// read through two phi'd addresses (z, and x with y); the build makes one
// arm a select. The normal case's result reaches the store as four integer
// lanes merged with the identity's copy (two 64-bit loads split, 0x3269e4);
// the build vectorises the four products and copies the identity with one
// 16-byte move. The dot product's registers differ (xmm6/xmm7 swapped).
Float4 FUN_00326870(float fromX, float fromY, float fromZ, float toX, float toY,
                    float toZ) /* derived name */
{
    float dot = toX * fromX + toZ * fromZ + toY * fromY;
    float lengths =
        (fromX * fromX + fromY * fromY + fromZ * fromZ) * (toX * toX + toY * toY + toZ * toZ);
    float cosine = dot * (1.0f / sqrtf(lengths));
    if (fabsf(cosine + 1.0f) < 1e-5f) {
        float x = fabsf(fromX);
        float y = fabsf(fromY);
        float z = fabsf(fromZ);
        Float4 axis;
        if (x < y) {
            if (x < z)
                axis = D_57cda90;
            else
                axis = D_57cdaa0;
        } else {
            if (y < z)
                axis = D_57cda00;
            else
                axis = D_57cdaa0;
        }
        float crossX = axis.z * fromY - axis.y * fromZ;
        float crossY = axis.x * fromZ - axis.z * fromX;
        float crossZ = axis.y * fromX - axis.x * fromY;
        float scale = 1.0f / sqrtf(crossX * crossX + crossY * crossY + crossZ * crossZ);
        return Float4(crossX * scale, crossY * scale, crossZ * scale, 0.0f);
    }
    float x = toZ * fromY - toY * fromZ;
    float y = toX * fromZ - toZ * fromX;
    float z = toY * fromX - toX * fromY;
    float w = sqrtf(lengths) + dot;
    float length = x * x + y * y + z * z + w * w;
    Float4 rotation;
    if (length > 1e-10f) {
        float scale = 1.0f / sqrtf(length);
        rotation = Float4(x * scale, y * scale, z * scale, w * scale);
    } else {
        rotation = D_57cd9f0;
    }
    return rotation;
}
