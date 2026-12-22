/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: a point turned by a rotation (the rotation's matrix, each
 * entry divided by its squared length, as FUN_01343890 builds it), written
 * to its first argument as a whole point whose w is the point's (no value
 * returned: rax is not set). tlg_game_object00774560.h's declaration is of
 * another name. */
// NONMATCHING: 292 bytes for 293, 66 instructions as the base (round 2174D, 2 compiles): every
// operand order, both spills and the balanced squared length are the base's, and the instructions
// after the products stand in its order; left: the registers, and x*y made after w*y. The operand
// orders fix the form (Reassociate's ranks): the division first, then the point read z, y, x, each
// row its two doubled terms in cyclic order and its diagonal last.
/* Never inlined (D106): the base calls it at all 695 of its sites, in 253 functions (no tail
 * jump, no copy of its body), and the link took it in line at a cost of 215 against 262, as the
 * other vector and rotation helpers that carry the mark. */
NOINLINE void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q) /* derived name */
{
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float ww = q.w * q.w;
    float xz = q.x * q.z;
    float wx = q.w * q.x;
    float xy = q.x * q.y;
    float wy = q.w * q.y;
    float yz = q.y * q.z;
    float wz = q.w * q.z;
    float wwzz = ww - zz;
    float xxyy = xx - yy;
    float inv = 1.0f / (xx + yy + zz + ww);
    *out = Float4A(
        (2.0f * ((xz + wy) * point.z + (xy - wz) * point.y) + (wwzz + xxyy) * point.x) * inv,
        (2.0f * ((xy + wz) * point.x + (yz - wx) * point.z) + (wwzz - xxyy) * point.y) * inv,
        (2.0f * ((yz + wx) * point.y + (xz - wy) * point.x) + (zz - xx - yy + ww) * point.z) * inv,
        point.w);
}
