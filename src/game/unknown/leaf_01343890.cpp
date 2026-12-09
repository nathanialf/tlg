/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"

/* derived names: the rotation matrix of a quaternion, each entry divided by
 * the quaternion's squared length, the position as the fourth row.
 * NONMATCHING: 22/64, 293 bytes for 292 (round 1656E, two compiles; 6/64
 * before). The whole function is one region of the post-RA top-down
 * scheduler, so the base's order follows from the registers: two values in
 * one register did not overlap before allocation. Read so from the base:
 * the reciprocal is made before the cross products (1.0 and w*z share
 * xmm0), the cross products before the first row (x ends at w*x, then
 * xmm6 holds xx - yy), in the order xy, xz, wy, yz with wz and wx held
 * back by their registers: the pairs (xy, wz), (xz, wy), (yz, wx). With
 * that order the instruction sequence is the base's up to four registers:
 * w, 1.0, zz, ww are xmm2, xmm0, xmm11, xmm1 in the base and xmm0, xmm1,
 * xmm2, xmm11 here, and so yz - wx is made before the stores here, after
 * the store at +0x14 in the base (it takes xmm1 there). Left: what gives
 * 1.0 the first register (greedy assigns short ranges in the order they
 * start: in the base 1.0's range starts before w's, or w was evicted).
 * FUN_0134ad10 (leaf_0134ad10.cpp) is the same function with a scale. */
void FUN_01343890(Matrix01343890 *out, const Float4A &q, const Float4A &position) /* derived name */
{
    const float x = q.x;
    const float y = q.y;
    const float z = q.z;
    const float w = q.w;
    const float xx = x * x;
    const float yy = y * y;
    const float zz = z * z;
    const float ww = w * w;
    const float inv = 1.0f / (xx + yy + zz + ww);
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
