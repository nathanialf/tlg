/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: this unit's own copies of a point moved onto a plane and of
 * the test for a point inside a triangle, and the nearest point of a
 * triangle. FUN_012144a0's unit (leaf_012144a0.cpp) holds the same three
 * bodies. */

/* derived names: a point moved onto a plane, the plane's normal and a point
 * on it given; the normal is normalized first by the reciprocal of its
 * length. 0, the point untouched, when every lane of the normal is under
 * 1e-10 in magnitude. The new point is built whole, then stored; its w is
 * left as it is. Local to its unit (the base holds one copy per unit), the
 * normal and the origin by reference: the link passes their lanes in xmm0 to
 * xmm5. Never inlined (D106): every call site a call (0xf4f63b, 0xf4f677, 0xf53233). */
static NOINLINE int FUN_00f53980(Float4A *point, const Float4A &normal,
                                 const Float4A &origin) /* derived name */
{
    if (fabsf(normal.x) < 1e-10f && fabsf(normal.y) < 1e-10f && fabsf(normal.z) < 1e-10f)
        return 0;
    const float scale =
        1.0f / sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    const float x = normal.x * scale;
    const float y = normal.y * scale;
    const float z = normal.z * scale;
    const float d = -(point->x * x + point->y * y + point->z * z);
    const float distance = (x * origin.x + y * origin.y + z * origin.z) + d;
    const Float4A move(distance * x, distance * y, distance * z, 0.0f);
    *point = Float4A(point->x + move.x, point->y + move.y, point->z + move.z, point->w);
    return 1;
}

/* derived name: the dot product of two vectors' first three lanes. A
 * function of its own: simplified there first, its sum starts from y's
 * product (0xf527db, 0xf52807); the plain sum of the same three products
 * starts from x's (86 of 88 instructions) */
static inline float dot(const Float4A &a, const Float4A &b) /* derived name */
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

/* derived names: whether a point lies inside the triangle (a, b, c). Local
 * to its unit, the four by reference (the link passes their lanes: twelve
 * floats, four of them on the stack). Never inlined (D106): every call site
 * a call (0xf43bd0 and three more, 0xf532aa). */
static NOINLINE int FUN_00f526f0(const Float4A &point, const Float4A &a, const Float4A &b,
                                 const Float4A &c) /* derived name */
{
    const Float4A v(b.x - a.x, b.y - a.y, b.z - a.z, 0.0f);
    const Float4A u(c.x - a.x, c.y - a.y, c.z - a.z, 0.0f);
    const Float4A w(point.x - a.x, point.y - a.y, point.z - a.z, 0.0f);
    const Float4A n(v.y * u.z - v.z * u.y, v.z * u.x - v.x * u.z, v.x * u.y - v.y * u.x, 0.0f);
    const Float4A r(n.y * v.z - n.z * v.y, n.z * v.x - n.x * v.z, n.x * v.y - n.y * v.x, 0.0f);
    const Float4A q(n.y * u.z - n.z * u.y, n.z * u.x - n.x * u.z, n.x * u.y - n.y * u.x, 0.0f);
    const float s = dot(q, w) / dot(q, v);
    const float t = dot(r, w) / dot(r, u);
    if (s < 0.0f || s > 1.0f || t < 0.0f || t > 1.0f || s + t > 1.0f)
        return 0;
    return 1;
}

float FUN_00f51880(Float4A &point, const Float4A &start, float ex, float ey,
                   float ez); /* derived name */

/* derived names: moves the point to the nearest point of the triangle (a,
 * b, c): onto its plane (FUN_00f53980, the normal the cross of the unit
 * edges a to c and a to b), and when it then lies outside the triangle
 * (FUN_00f526f0), onto the nearest of its three edges (FUN_00f51880 each
 * from the plane's point). Nothing for a triangle with an edge from a under
 * 1e-30 squared, or a normal FUN_00f53980 refuses. */
void FUN_00f530e0(Float4A &point, const Float4A &a, const Float4A &b,
                  const Float4A &c) /* derived name */
{
    const Float4A from(a);
    const float ux = c.x - from.x;
    const float uy = c.y - from.y;
    const float uz = c.z - from.z;
    const float ulength2 = ux * ux + uy * uy + uz * uz;
    if (ulength2 < 1e-30f)
        return;
    const float vx = b.x - from.x;
    const float vy = b.y - from.y;
    const float vz = b.z - from.z;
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
    const Float4A normal(nuy * nvz - nuz * nvy, nuz * nvx - nux * nvz, nux * nvy - nuy * nvx, 0.0f);
    if (!FUN_00f53980(&point, normal, a))
        return;
    if (FUN_00f526f0(point, a, b, c))
        return;
    const Float4Data start = point;
    float nearest = 3.4028235e38f;
    Float4A moved;
    moved = start;
    float distance = FUN_00f51880(moved, a, b.x, b.y, b.z);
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
