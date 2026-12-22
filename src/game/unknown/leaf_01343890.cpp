/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_types.h"

/* derived names: the rotation matrix of a quaternion, each entry divided by
 * the quaternion's squared length, the position as the fourth row.
 * The quaternion's lanes are read where each product is written (no local
 * copies): w is then loaded after the three squares before it, which is
 * what the base's registers show (round 1669E; the order was found by
 * e1669/irsearch.py over the link-stage IR, then written).
 * FUN_0134ad10 (leaf_0134ad10.cpp) is the same function with a scale.
 * Never inlined (D106): the base calls it at all 35 sites (0x51969f to
 * 0x1343d3a), no caller holds its body in line (no division with the four
 * squares and six doublings about it), and without the mark this build
 * takes it into FUN_00760bf0 (cost 180 under 262), whose call is at
 * 0x760c1f. */
NOINLINE void FUN_01343890(Matrix01343890 *out, const Float4A &q,
                           const Float4A &position) /* derived name */
{
    const float xx = q.x * q.x;
    const float yy = q.y * q.y;
    const float zz = q.z * q.z;
    const float ww = q.w * q.w;
    const float inv = 1.0f / (xx + yy + zz + ww);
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
