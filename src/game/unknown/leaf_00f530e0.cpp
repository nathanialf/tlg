/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

int FUN_00f53980(Float4A *point, float x, float y, float z, float originX, float originY,
                 float originZ); /* derived name */
/* derived name: whether the point (px, py, pz) lies inside the triangle
 * (a, b, c) (not traced) */
int FUN_00f526f0(float px, float py, float pz, float ax, float ay, float az, float bx, float by,
                 float bz, float cx, float cy, float cz);
float FUN_00f51880(Float4A &point, const Float4A &start, float ex, float ey,
                   float ez); /* derived name */

/* derived names: moves the point to the nearest point of the triangle (a,
 * b, c): onto its plane (FUN_00f53980, the normal the cross of the unit
 * edges a to c and a to b), and when it then lies outside the triangle
 * (FUN_00f526f0), onto the nearest of its three edges (FUN_00f51880 each
 * from the plane's point). Nothing for a triangle with an edge from a under
 * 1e-30 squared, or a normal FUN_00f53980 refuses. */
// NONMATCHING: 697 bytes for 692, 75/156 single-unit (round 1485E, 4 compiles): two places. The squared
// lengths' sums: the base adds (y*y + x*x) + z*z, the build (x*x + z*z) + y*y (Reassociate's ranks;
// cookbook 36944: a sum kept in source order is one folded at the link, a length helper of another
// unit?). The start's copy: the base loads the point once, `vmovups` (a 4-byte-aligned vector load,
// as SLP makes of lane loads), and stores it to the start and the candidate; here two `vmovaps` loads
// of the point (the candidate's memcpy forwarded to the point). Lane-wise copies of the start (its
// copy constructor) give integer moves (SROA slices the alloca for the memcpy into the point).
void FUN_00f530e0(Float4A &point, const Float4A &a, const Float4A &b,
                  const Float4A &c) /* derived name */
{
    const float ux = c.x - a.x;
    const float uy = c.y - a.y;
    const float uz = c.z - a.z;
    const float ulength2 = ux * ux + uy * uy + uz * uz;
    if (ulength2 < 1e-30f)
        return;
    const float vx = b.x - a.x;
    const float vy = b.y - a.y;
    const float vz = b.z - a.z;
    const float vlength2 = vx * vx + vy * vy + vz * vz;
    if (vlength2 < 1e-30f)
        return;
    const float us = 1.0f / sqrtf(ulength2);
    const float nux = us * ux;
    const float nuy = us * uy;
    const float nuz = us * uz;
    const float vs = 1.0f / sqrtf(vlength2);
    const float nvx = vs * vx;
    const float nvy = vs * vy;
    const float nvz = vs * vz;
    if (!FUN_00f53980(&point, nuy * nvz - nuz * nvy, nuz * nvx - nux * nvz, nux * nvy - nuy * nvx,
                      a.x, a.y, a.z))
        return;
    const float bx = b.x;
    const float by = b.y;
    const float bz = b.z;
    if (FUN_00f526f0(point.x, point.y, point.z, a.x, a.y, a.z, bx, by, bz, c.x, c.y, c.z))
        return;
    Float4A start;
    start = point;
    float nearest = 3.4028235e38f;
    Float4A moved;
    moved = start;
    float distance = FUN_00f51880(moved, a, bx, by, bz);
    if (distance < nearest) {
        nearest = distance;
        point = moved;
    }
    moved = start;
    distance = FUN_00f51880(moved, b, c.x, c.y, c.z);
    if (distance < nearest) {
        nearest = distance;
        point = moved;
    }
    moved = start;
    distance = FUN_00f51880(moved, c, a.x, a.y, a.z);
    if (distance < nearest)
        point = moved;
}
