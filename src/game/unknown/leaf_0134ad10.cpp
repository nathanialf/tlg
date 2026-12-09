/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"

/* derived names: FUN_01343890 with a scale: the rotation matrix of a
 * quaternion, each entry multiplied by the scale and divided by the
 * quaternion's squared length (`vdivss xmm0, xmm0, xmm3` at 0x134ad5d), the
 * position as the fourth row. Called by FUN_002ca480 and FUN_00760bf0 with
 * the float at +0x60 of an object whose rotation is at +0x50 and position
 * at +0x40. */
// NONMATCHING: 13/63, 284 bytes for 284 (round 1669E, 1 compile; 9/63 at 285 before): the equal
// form of FUN_01343890 (the lanes read where each product is written). The size is the base's;
// the registers are not: the base has scale xmm0, z xmm1, ww xmm2, the sum xmm3, xx xmm4, y xmm5,
// x xmm6, w xmm7 (here z xmm7, w xmm3), with all sixteen in use, so greedy's evictions decide and
// the pre-allocation order is not readable by hand. e1669/irsearch.py over this unit's link-stage
// IR (d_134ad10_n.ll, best so far d_134ad10_n.ll.best.ll: 40 instructions aligned after 600
// tries) has not found the order yet; it found the sibling's in 900. Next: more runs from the
// saved best, then read the order it finds as source, as the sibling's was.
void FUN_0134ad10(Matrix01343890 *out, const Float4A &q, const Float4A &position,
                  float scale) /* derived name */
{
    const float xx = q.x * q.x;
    const float yy = q.y * q.y;
    const float zz = q.z * q.z;
    const float ww = q.w * q.w;
    const float inv = scale / (xx + yy + zz + ww);
    const float xy = q.x * q.y;
    const float wz = q.w * q.z;
    const float xz = q.x * q.z;
    const float wy = q.w * q.y;
    const float yz = q.y * q.z;
    const float wx = q.w * q.x;
    out->rows[0].set((xx - yy - zz + ww) * inv, 2.0f * (xy + wz) * inv, 2.0f * (xz - wy) * inv,
                     0.0f);
    out->rows[1].set(2.0f * (xy - wz) * inv, (yy - xx - zz + ww) * inv, 2.0f * (yz + wx) * inv,
                     0.0f);
    out->rows[2].set(2.0f * (xz + wy) * inv, 2.0f * (yz - wx) * inv, (zz - xx - yy + ww) * inv,
                     0.0f);
    out->rows[3] = position;
}
