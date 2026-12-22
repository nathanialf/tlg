/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix0134ad10.h"
#include "tlg_types.h"

/* derived names: FUN_01343890 with a scale: the rotation matrix of a
 * quaternion, each entry multiplied by the scale and divided by the
 * quaternion's squared length (`vdivss xmm0, xmm0, xmm3` at 0x134ad5d), the
 * position as the fourth row. Called by FUN_002ca480 and FUN_00760bf0 with
 * the scale of a physics shape (tlg_game_physicsshape.h). Never inlined
 * (D106), as FUN_01343890: the base calls it at both sites (0x2cc834,
 * 0x760c67), neither caller holds its body in line, and without the mark
 * this build takes it into FUN_00760bf0 (cost 175 under 262). The scale
 * stands before the position: FUN_00760bf0 reads it (0x760c28) before it
 * fills the point it hands on (0x760c43 to 0x760c5d). */
// NONMATCHING: 13/63, 284 bytes for 284 (round 1669E, 1 compile; 9/63 at 285 before): the equal
// form of FUN_01343890 (the lanes read where each product is written). The size is the base's;
// the registers are not: the base has scale xmm0, z xmm1, ww xmm2, the sum xmm3, xx xmm4, y xmm5,
// x xmm6, w xmm7 (here z xmm7, w xmm3), with all sixteen in use, so greedy's evictions decide and
// the pre-allocation order is not readable by hand.
// Round 1671E, no source compile, about 4,500 orders of this unit's link-stage IR through the
// code generator alone (e1671/atom_134ad10.py, irsearch2.py, perm_134ad10.py, scored by
// regscore.py: the (value, register) pairs shared with the base):
//  - the six products in every order, the rest as here (720 orders): no order is the base's
//    (37 instructions aligned at best), so the difference is not the products' order alone;
//  - best found (d_134ad10_a.ll.best2.ll): 43 of the base's 49 pairs, 42 instructions aligned.
//    What it has that this source has not: yy + xx made BEFORE w is loaded (it then keeps a
//    register of its own, the base's xmm10), and in the third row yz - wx made before wy + xz.
//    What it still lacks: y and w exchanged (xmm7 / xmm5 for the base's xmm5 / xmm7), and
//    yz, wy, xy, wx in xmm1, xmm10, xmm14, xmm15 for the base's xmm15, xmm14, xmm10, xmm1.
//  - what the base's registers say: xy takes xmm10 after yy + xx has died (xy is made after the
//    sum), wz takes the sum's xmm3 (after the division), wx takes z's xmm1 (after wz, z's last
//    use); xz, yz and wy sit in xmm13..xmm15 with the long values, xy does not (in the sibling
//    xy is the long one). Orders written by hand from that reading score far lower (9 to 30
//    pairs): one moved line re-deals every register, so the reading is not yet a source form.
// Next: the search with moves of whole source statements over the squares and the sum as well
// (atom_134ad10.py's X Y Z W D13..D16 atoms, started from the best line order above).
NOINLINE void FUN_0134ad10(Matrix01343890 *out, const Float4A &q, float scale,
                           const Float4A &position) /* derived name */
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
