/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the target moved toward the point about the centre (not
 * written; the result is a copy of the centre when the point lies on it
 * within 1e-10 per axis, 0x11ca67b) */
void FUN_011ca600(Float4A *result, const Float4A &centre, const Float4A &point); /* derived name */

/* derived names: a point held on a sphere about the centre, toward the
 * target: the target moved by FUN_011ca600, refused when it moved farther
 * than the radius or not at all; else the point keeps its distance from the
 * centre and takes the direction from the centre to the target pushed out
 * to the radius, with the centre's w (caller FUN_011c30b0). */
// NONMATCHING: 110/127, 543 bytes against 542 (round 1669E, 7 compiles; 47/127 at 546 before). The
// base's IR is known exactly: e1669/d_11ca3e0_e.ll with block 0 as `tx ty tz mx sx my sy mz sz`
// goes through the code generator alone to the base's bytes (irdiag.sh; perm_11ca3e0.py holds the
// orders tried). Landed from it: the offset a vector local worked in place one operation over
// the three lanes at a time (products, sums, differences; the tail's products then sums, then the
// stores); target's three lanes read before the differences. Two facts remain:
// (1) block 26's sums are `target + product` in the base (`vaddss xmm4, xmm1, xmm4`), product
// first here. Reassociate puts the higher rank first, so in the base's unit target's lanes were
// LOADS made after the quotient, not the entry block's: something between the two reads starts a
// new generation for the EarlyCSE before Reassociate (a store, a call, or the end of moved's
// lifetime). Measured: with moved in an inner block scope (its lifetime ends after the
// differences) the sums come out target first (106/127 at 542, not kept: a scope made to move a
// lifetime); stores to moved or to the offset in block 26 stay in the code (573 B); a bool helper
// holding the two tests reorders them (20/129). The natural candidates: the call of FUN_011ca600
// and the difference inside one inline function (its local's lifetime ends at the return), or a
// vector helper that is a call at the unit stage and inlined by the link.
// (2) the join's three phis are x, y, z in the base (z, y, x here, from three scalars or from the
// vector's slices alike): the offset's lanes were promoted in the reverse order, as slices that
// SROA had to visit twice, or at the link.
int FUN_011ca3e0(Float4A *point, const Float4A &centre, const Float4A &target,
                 float radius) /* derived name */
{
    Float4A moved;
    moved = target;
    FUN_011ca600(&moved, centre, *point);
    const float tx = target.x;
    const float ty = target.y;
    const float tz = target.z;
    Float4A diff;
    diff.x = moved.x - tx;
    diff.y = moved.y - ty;
    diff.z = moved.z - tz;
    const float distanceSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    if (distanceSq > radius * radius)
        return 0;
    if (distanceSq < 1e-10f)
        return 0;
    const float scale = radius / sqrtf(distanceSq);
    diff.x *= scale;
    diff.y *= scale;
    diff.z *= scale;
    diff.x = target.x + diff.x;
    diff.y = target.y + diff.y;
    diff.z = target.z + diff.z;
    diff.x -= centre.x;
    diff.y -= centre.y;
    diff.z -= centre.z;
    const float length = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    if (length > 1e-10f) {
        const float inverse = 1.0f / length;
        diff.x = inverse * diff.x;
        diff.y = inverse * diff.y;
        diff.z = inverse * diff.z;
    }
    const float rx = point->x - centre.x;
    const float ry = point->y - centre.y;
    const float rz = point->z - centre.z;
    const float distance = sqrtf(rx * rx + ry * ry + rz * rz);
    diff.x *= distance;
    diff.y *= distance;
    diff.z *= distance;
    point->set(diff.x + centre.x, diff.y + centre.y, diff.z + centre.z, centre.w);
    return 1;
}
