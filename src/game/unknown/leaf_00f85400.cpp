/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_libc.h"

/* derived names: where the segment from q to p crosses the plane through
 * (ox, oy, oz) whose unit normal is (nx, ny, nz): the two ends' distances
 * to the plane (one under a hundred-thousandth counts as none), no crossing
 * where both ends lie in the plane or on one side of it, else the point at
 * the distances' ratio from q, p's fourth word copied, written through out.
 * The plane's point nearest the origin is made once and read for both ends
 * (0xf8541e, 0xf85422, 0xf85426). It returns an int (`mov eax, 1` at
 * 0xf85529; its callers test eax, 0xf7ed3f). The neighbour of FUN_00f85530
 * (leaf_00f85530.cpp); its twin is FUN_0126ed30 (leaf_0126ed30.cpp).
 * Inferred, not from a registration: q comes by reference. The base sums
 * each end's distance with the y term ahead of the x term (0xf85455,
 * 0xf85475), which is the optimiser's order for terms that hold a value
 * read from memory (p's, q's), and not its order for three by-value floats
 * (measured, round 2498S: 297 bytes with q as three floats). */
// NONMATCHING: q comes through its address here and as three floats in the base (xmm6, xmm7 and the stack at 0xf85408): the link's promotion of a local function's argument, which needs the caller FUN_00f7d610 in the module; the row waits on the caller
int FUN_00f85400(Float4 &out, const Float4 &p, float ox, float oy, float oz, float nx, float ny,
                 float nz, const Float4 &q) /* derived name */
{
    const float d = ox * nx + oy * ny + oz * nz;
    const float cx = d * nx;
    const float cy = d * ny;
    const float cz = d * nz;
    float s = (cx - q.x) * nx + (cy - q.y) * ny + (cz - q.z) * nz;
    float t = (cx - p.x) * nx + (cy - p.y) * ny + (cz - p.z) * nz;
    if (fabsf(s) < 0.00001f)
        s = 0.0f;
    if (fabsf(t) < 0.00001f)
        t = 0.0f;
    if (s == 0.0f && t == 0.0f)
        return 0;
    if ((s >= 0.0f && t <= 0.0f) || (s <= 0.0f && t >= 0.0f)) {
        const float r = fabsf(s) / (fabsf(s) + fabsf(t));
        Float4 hit(p);
        hit.x = q.x + (p.x - q.x) * r;
        hit.y = q.y + (p.y - q.y) * r;
        hit.z = q.z + (p.z - q.z) * r;
        out = hit;
        return 1;
    }
    return 0;
}
