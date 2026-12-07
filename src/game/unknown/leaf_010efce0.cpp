/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: where the line from origin towards target meets the plane
 * through (px, py, pz) with the given normal, written through out with
 * origin's fourth word; out is left as it was when origin and target lie
 * within 1e-15 of each other or the line runs along the plane (|cos| at most
 * 1e-10). One caller, FUN_010ddf10 (its own neighbourhood). */
// NONMATCHING: 266 bytes for 271 (4 compiles, round 1575D): every block and the rsqrt step are the base's;
// left (1) the numerator's association: the base forms -(ox*nx) - oy*ny - oz*nz (a `vxorps` of the first
// product) and adds the point's dot last; the build forms the point's dot first and subtracts the three
// products (written as one sum with the point's terms: Reassociate factors the normal out, (px - ox) * nx).
// Round 1578D, one compile: `(-(o . n) - distance) / cosine` joins the two sums into one tree too
// (BreakUpSubtract's NegateValue returns the dot under the negation), factored again. The base's two
// separate sums, (py*ny + px*nx) + pz*nz and -(ox*nx) - oy*ny - oz*nz, with no factoring, say they were
// never one tree at stage 1 (the reading, not compiled: one of them is a value from a function of another
// unit, joined at the link (no Reassociate there, cookbook 36944)); no out-of-line helper of that body
// exists in the base (scan of game functions under 0x50 bytes); (2) the prologue's registers and order: the
// base loads origin x, y, z into xmm13/14/8 and subtracts in place into the target's registers, the
// length's sum (y + x) + z.
void FUN_010efce0(Float4 &out, const Float4 &normal, const Float4 &origin, float px, float py,
                  float pz, float tx, float ty, float tz) /* derived name */
{
    float dx = tx - origin.x;
    float dy = ty - origin.y;
    float dz = tz - origin.z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    if (lengthSquared >= 1e-30f) {
        const float inverse = 1.0f / sqrtf(lengthSquared);
        dx *= inverse;
        dy *= inverse;
        dz *= inverse;
        const float cosine = dx * normal.x + dy * normal.y + dz * normal.z;
        if (fabsf(cosine) > 1e-10f) {
            const float distance = -(normal.x * px + normal.y * py + normal.z * pz);
            const float t =
                -(distance + origin.x * normal.x + origin.y * normal.y + origin.z * normal.z) /
                cosine;
            out = Float4(origin.x + dx * t, origin.y + dy * t, origin.z + dz * t, origin.w);
        }
    }
}
