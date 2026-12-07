/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clamp.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the bounds of the segment's parameter, referenced by
 * address (the clamp's `lea` of each; FUN_012e0f00 shares them) */
static const float D_14e2f84 = 0.0f;
static const float D_14e2f88 = 1.0f;

/* derived names: the closest points of a segment and a line: the segment
 * from `start` to (ex, ey, ez), the line through `origin` and (tx, ty, tz).
 * The point of the segment is written through onSegment with start's fourth
 * word, the point of the line through onLine with origin's; 0 and nothing
 * written when the line's two points lie within 1e-15 of each other. A
 * segment shorter than 1e-5 squared is taken at its start; lines nearly
 * parallel (the determinant under 1e-5) at the start too. One caller,
 * FUN_010d2680 (twice). */
// NONMATCHING: 523 bytes for 557 (5 compiles, round 1583D). Equal in kind: the blocks up to the clamp, the
// rsqrt step, the absolute determinant's blend, the guarded division, and the clamp through two `cmov`s of
// addresses (the bounds the file's two constants, `lea` of each; the value a temporary: no frame, no guard,
// its slot at [rsp-4] as the base). Left: (1) the degenerate segment's test: the base keeps a branch round
// `t += s * along` (`vucomiss; jbe`) beside a select of s (`vcmpless; vandnps`, one load of the clamp
// before both); this build folds the if/else (FoldTwoEntryPHINode, SimplifyCFG.cpp:1793, cost 2 within
// PHINodeFoldingThreshold) and InstCombine makes t's update unconditional. Two ifs, and the clamp kept as
// a reference read again in the branch, fold the same (compiles 4, 5). Lead: the fold is refused with more
// than three phis in the merge block (SimplifyCFG.cpp:1817) or a then-block cost over 2: the merge the base
// keeps carries more than t at stage 1; (2) the registers and schedule of the products before the clamp
// (the base parks start's x and y and the line's y on the stack at -0xc, -8, -0x10; sums reassociated
// e.y*e.y + (e.x*e.x + e.z*e.z), cookbook 3265). Round 1586D, two compiles, both reverted: s and t both
// assigned in one if with the clamp inside it sinks the determinant, its division and the clamp into the
// branch (497 bytes); the segment's point written in the if and in an else (start alone) splits its
// stores by arm and sinks z's (540 bytes). Neither keeps the base's select of s beside a branch round t.
int FUN_010d5370(Float4 &onSegment, Float4 &onLine, const Float4 &start, const Float4 &origin,
                 float ex, float ey, float ez, float tx, float ty, float tz) /* derived name */
{
    float dx = tx - origin.x;
    float dy = ty - origin.y;
    float dz = tz - origin.z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    if (lengthSquared < 1e-30f)
        return 0;
    const float sx = ex - start.x;
    const float sy = ey - start.y;
    const float sz = ez - start.z;
    const float inverse = 1.0f / sqrtf(lengthSquared);
    const float fx = start.x - origin.x;
    const float fy = start.y - origin.y;
    const float fz = start.z - origin.z;
    dx *= inverse;
    dy *= inverse;
    dz *= inverse;
    const float segmentSquared = sx * sx + sy * sy + sz * sz;
    const float along = dx * sx + dy * sy + dz * sz;
    float t = dx * fx + dy * fy + dz * fz;
    const float determinant = segmentSquared - along * along;
    const float size = determinant > 0.0f ? determinant : -determinant;
    float inverseDeterminant = 0.0f;
    if (size >= 1e-5f)
        inverseDeterminant = 1.0f / determinant;
    float s = clampTo(inverseDeterminant * (t * along - (fx * sx + fy * sy + fz * sz)), D_14e2f84,
                      D_14e2f88);
    if (segmentSquared > 1e-5f)
        t += s * along;
    else
        s = 0.0f;
    onSegment = Float4(start.x + s * sx, start.y + s * sy, start.z + s * sz, start.w);
    onLine = Float4(origin.x + t * dx, origin.y + t * dy, origin.z + t * dz, origin.w);
    return 1;
}
