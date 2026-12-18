/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00326470 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57cdb20(D_15ca420, false);
Name D_57cdb24(D_15cb5dd, false);
Name D_57cdb28(D_15cb5e6, false);

/* derived names: the shortest rotation that turns the direction `from`
 * into the direction `to`, as a quaternion (x, y, z, w): the cross product
 * with w the product of the lengths plus the dot product, normalised; the
 * identity (this unit's VECTOR_W) when that is too short to normalise; for
 * opposite directions (the cosine within 1e-5 of -1) a half turn about the
 * cross product of `from` with the unit axis of its smallest component
 * (the axis read through its address: 0x326919, 0x3269d4, 0x326a0c). The
 * result is written through the first argument (the base leaves rax alone). */
// NONMATCHING: 542 bytes for 561 (round 2066C, five compiles). The branches,
// the identity's two 64-bit loads and the lane stores are the base's. Left:
// the base reads the axis through two phi'd addresses per arm (z, and x with
// y: `lea rax, X+8; lea rcx, X`, 0x326919), the build through one (`[rax+8]`);
// the x/y pair looks like a 64-bit load split by the DAG, widened by GVN
// before InstCombine folds the arms' loads into a load of a phi (a copy into
// a local folds first and gives selects). The dot product's xmm6/xmm7 swapped.
void FUN_00326870(Float4 &result, float fromX, float fromY, float fromZ, float toX, float toY,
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
        const Float4Data *axis;
        if (x < y) {
            if (x < z)
                axis = &VECTOR_X.data();
            else
                axis = &VECTOR_Z.data();
        } else {
            if (y < z)
                axis = &VECTOR_Y.data();
            else
                axis = &VECTOR_Z.data();
        }
        float crossX = axis->z * fromY - axis->y * fromZ;
        float crossY = axis->x * fromZ - axis->z * fromX;
        float crossZ = axis->y * fromX - axis->x * fromY;
        float scale = 1.0f / sqrtf(crossX * crossX + crossY * crossY + crossZ * crossZ);
        result = Float4(crossX * scale, crossY * scale, crossZ * scale, 0.0f);
        return;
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
        rotation = VECTOR_W.data();
    }
    result = rotation;
}
