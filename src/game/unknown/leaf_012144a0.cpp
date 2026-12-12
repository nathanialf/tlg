/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* FUN_00f530e0's text again (leaf_00f530e0.cpp): the base's copy at
 * 0x12144a0 calls its own copies of the three callees, 0x1215740 (of
 * 0xf53980), 0x1215830 (of 0xf526f0, leaf_01215830.cpp) and 0x1212f60 (of
 * 0xf51880), as each unit keeps its own. */
int FUN_01215740(Float4A *point, float x, float y, float z, float originX, float originY,
                 float originZ); /* derived name */
int FUN_01215830(float px, float py, float pz, float ax, float ay, float az, float bx, float by,
                 float bz, float cx, float cy, float cz); /* derived name */
float FUN_01212f60(Float4A &point, const Float4A &start, float ex, float ey,
                   float ez); /* derived name */

/* derived names: moves the point to the nearest point of the triangle (a,
 * b, c): onto its plane (FUN_01215740, the normal the cross of the unit
 * edges a to c and a to b), and when it then lies outside the triangle
 * (FUN_01215830), onto the nearest of its three edges (FUN_01212f60 each
 * from the plane's point). Nothing for a triangle with an edge from a under
 * 1e-30 squared, or a normal FUN_01215740 refuses. */
// NONMATCHING: 134/155, 693 bytes for 692 (round 1814C), the same as FUN_00f530e0: its note holds the divergence.
void FUN_012144a0(Float4A &point, const Float4A &a, const Float4A &b,
                  const Float4A &c) /* derived name */
{
    const float ux = c.x - a.x;
    const float uy = c.y - a.y;
    const float uz = c.z - a.z;
    const float ulength2 = ux * ux + uy * uy + uz * uz;
    const float us = 1.0f / sqrtf(ulength2);
    const float nux = us * ux;
    const float nuy = us * uy;
    const float nuz = us * uz;
    const float vx = b.x - a.x;
    const float vy = b.y - a.y;
    const float vz = b.z - a.z;
    const float vlength2 = vx * vx + vy * vy + vz * vz;
    const float vs = 1.0f / sqrtf(vlength2);
    const float nvx = vs * vx;
    const float nvy = vs * vy;
    const float nvz = vs * vz;
    if (ulength2 < 1e-30f || vlength2 < 1e-30f)
        return;
    if (!FUN_01215740(&point, nuy * nvz - nuz * nvy, nuz * nvx - nux * nvz, nux * nvy - nuy * nvx,
                      a.x, a.y, a.z))
        return;
    const float bx = b.x;
    const float by = b.y;
    const float bz = b.z;
    if (FUN_01215830(point.x, point.y, point.z, a.x, a.y, a.z, bx, by, bz, c.x, c.y, c.z))
        return;
    const Float4Data start = point;
    float nearest = 3.4028235e38f;
    Float4A moved;
    moved = start;
    float distance = FUN_01212f60(moved, a, bx, by, bz);
    if (distance < nearest) {
        nearest = distance;
        point = moved;
    }
    moved = start;
    distance = FUN_01212f60(moved, b, c.x, c.y, c.z);
    if (distance < nearest) {
        nearest = distance;
        point = moved;
    }
    moved = start;
    distance = FUN_01212f60(moved, c, a.x, a.y, a.z);
    if (distance < nearest)
        point = moved;
}
