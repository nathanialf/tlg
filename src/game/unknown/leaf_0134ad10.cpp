/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"

/* derived names: FUN_01343890 with a scale: the rotation matrix of a
 * quaternion, each entry multiplied by the scale and divided by the
 * quaternion's squared length (`vdivss xmm0, xmm0, xmm3` at 0x134ad5d), the
 * position as the fourth row. Called by FUN_002ca480 and FUN_00760bf0 with
 * the float at +0x60 of an object whose rotation is at +0x50 and position
 * at +0x40. */
// NONMATCHING: 9/63, 285 bytes for 284 (round 1656E, one compile, FUN_01343890's form). The base
// loads x, z, y, w in that order and has the cross products xz, yz, wy first (xy, wz and wx wait for
// their registers), where FUN_01343890's are xy, xz, wy, yz after x, y, z, w: the first use of z
// comes before the first use of y here, so this function's products or its sum of squares are
// written in another order than its sibling's. Not found in one compile; the reading of the
// sibling's note applies (one post-RA region: the registers decide the order).
void FUN_0134ad10(Matrix01343890 *out, const Float4A &q, const Float4A &position,
                  float scale) /* derived name */
{
    const float x = q.x;
    const float y = q.y;
    const float z = q.z;
    const float w = q.w;
    const float xx = x * x;
    const float yy = y * y;
    const float zz = z * z;
    const float ww = w * w;
    const float inv = scale / (xx + yy + zz + ww);
    const float xy = x * y;
    const float wz = w * z;
    const float xz = x * z;
    const float wy = w * y;
    const float yz = y * z;
    const float wx = w * x;
    out->rows[0].set((xx - yy - zz + ww) * inv, 2.0f * (xy + wz) * inv, 2.0f * (xz - wy) * inv,
                     0.0f);
    out->rows[1].set(2.0f * (xy - wz) * inv, (yy - xx - zz + ww) * inv, 2.0f * (yz + wx) * inv,
                     0.0f);
    out->rows[2].set(2.0f * (xz + wy) * inv, 2.0f * (yz - wx) * inv, (zz - xx - yy + ww) * inv,
                     0.0f);
    out->rows[3] = position;
}
