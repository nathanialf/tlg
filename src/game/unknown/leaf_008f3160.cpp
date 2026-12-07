/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b54b8.h"
#include "tlg_libc.h"

/* derived names: CustomWaterCameraForwardInteraction's slot 13 (vtable
 * 0x16b0808): the camera's position is the translation of the view's
 * inverse (its fourth row, by cofactors over the 2x2 minors; the origin when
 * the determinant is about zero); moved back by the offset along the view's
 * forward axis flattened to the ground when that is not about zero; the grid
 * then laid over it (FUN_008f2d70) */
// NONMATCHING: single-file 18/164, 717 bytes for 729: every product and minor is the base's, the
// order is not: the base loads the view's +0x24 early and +0x38 late (spilled), computes the
// translation's x last, and keeps the -0.5 of the square root as a memory operand
void Object016b0808::slot13(const Matrix01343890 *view)
{
    const Float4A &r0 = view->rows[0];
    const Float4A &r1 = view->rows[1];
    const Float4A &r2 = view->rows[2];
    const Float4A &r3 = view->rows[3];

    const float zw01 = r0.z * r1.w - r0.w * r1.z;
    const float zw02 = r0.z * r2.w - r0.w * r2.z;
    const float zw03 = r0.z * r3.w - r0.w * r3.z;
    const float zw12 = r1.z * r2.w - r1.w * r2.z;
    const float zw13 = r1.z * r3.w - r1.w * r3.z;
    const float zw23 = r2.z * r3.w - r2.w * r3.z;
    const float determinant = r0.x * (r1.y * zw23 - r2.y * zw13 + r3.y * zw12) +
                              r1.x * (r2.y * zw03 - r3.y * zw02 - r0.y * zw23) +
                              r2.x * (r3.y * zw01 - r1.y * zw03 + r0.y * zw13) -
                              r3.x * (r2.y * zw01 - r1.y * zw02 + r0.y * zw12);

    float x = 0.0f, y = 0.0f, z = 0.0f;
    if ((determinant > 0.0f ? determinant : -determinant) > 1e-5f) {
        const float xy01 = r0.y * r1.x - r0.x * r1.y;
        const float xy02 = r0.x * r2.y - r0.y * r2.x;
        const float xy03 = r0.x * r3.y - r0.y * r3.x;
        const float xy12 = r1.y * r2.x - r1.x * r2.y;
        const float xy13 = r1.x * r3.y - r1.y * r3.x;
        const float xy23 = r2.x * r3.y - r2.y * r3.x;
        const float inverse = 1.0f / determinant;
        x = (r2.z * xy13 + r3.z * xy12 - r1.z * xy23) * inverse;
        y = (r3.z * xy02 - r2.z * xy03 + r0.z * xy23) * inverse;
        z = (r1.z * xy03 + r3.z * xy01 - r0.z * xy13) * inverse;
    }
    Float4A position(x, y, z, 1.0f);

    const float length = sqrtf(r0.z * r0.z + r2.z * r2.z);
    if (length > 0.01f) {
        const float scale = offset / length;
        position.x = x - scale * r0.z;
        position.y = y;
        position.z = z - scale * r2.z;
    }
    FUN_008f2d70(&position);
}
