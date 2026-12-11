/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"

/* derived names: a triangle prepared for point tests: its plane (the normal
 * scaled so its largest component is one, then the distance), its corners,
 * the two edges from the first corner (w the far corner's), and the two rows
 * that take an offset from the first corner to the edges' weights (zero
 * when the triangle is degenerate) */
struct Triangle01382960 { /* derived name */
    Float4A plane;        /* +0x0 */
    Float4A corner0;      /* +0x10 */
    Float4A corner1;      /* +0x20 */
    Float4A corner2;      /* +0x30 */
    Float4A edge1;        /* +0x40 */
    Float4A edge2;        /* +0x50 */
    Float4A weight1;      /* +0x60 */
    Float4A weight2;      /* +0x70 */
    int valid;            /* +0x80 */
};

/* The magnitude written out, not fabsf (as leaf_01166300.cpp). */
static inline float absolute(float x) /* derived name */
{
    return x > 0.0f ? x : -x;
}

static const float TRIANGLE_EPSILON = 1e-4f; /* derived name */

/* derived name: the triangle of three corners */
// NONMATCHING: 130/149, 706 bytes for 709 (round 1713E, 3 compiles): both determinants are the base's now (the
// products' operand order and the sums' grouping: Reassociate's ranks, the IR fast-math): the second cross product is
// worked out BEFORE the first determinant (its e1 lanes loaded z, y, x ahead of the dot product, so `az * e1.z` and
// the z product added first, 0x1382adc; MachineSink puts it back behind the test, 0x1382afe), and the second
// determinant is unconditional (`valid = |det1| > e && |det2| > e`: x + z then y, 0x1382b46). Left: allocation in the
// second determinant's block: the base spills the cross product's y to the stack (`vmovss [rsp-0x2c], xmm4`,
// 0x1382b35, multiplied from memory at 0x1382b83) and keeps its x in xmm15; the build copies both (xmm10, xmm15).
void FUN_01382960(Triangle01382960 *triangle, const Float4A &corner0, const Float4A &corner1,
                  const Float4A &corner2)
{
    triangle->corner0 = corner0;
    const Float4A &origin = triangle->corner0;
    triangle->edge1 =
        Float4A(corner1.x - origin.x, corner1.y - origin.y, corner1.z - origin.z, corner1.w);
    triangle->edge2 =
        Float4A(corner2.x - origin.x, corner2.y - origin.y, corner2.z - origin.z, corner2.w);
    triangle->corner1 = corner1;
    triangle->corner2 = corner2;

    const Float4A &e1 = triangle->edge1;
    const Float4A &e2 = triangle->edge2;
    const float cx = e1.y * e2.z - e1.z * e2.y;
    const float cy = e1.z * e2.x - e1.x * e2.z;
    const float cz = e1.x * e2.y - e1.y * e2.x;
    const float sizeX = absolute(cx);
    const float sizeY = absolute(cy);
    const float sizeZ = absolute(cz);
    float largest = sizeX > sizeY ? sizeX : sizeY;
    largest = largest > sizeZ ? largest : sizeZ;
    Float4A normal(0.0f, 0.0f, 0.0f, 0.0f);
    if (largest > TRIANGLE_EPSILON)
        normal.set(cx / largest, cy / largest, cz / largest, 0.0f);
    const float nx = normal.x;
    const float ny = normal.y;
    const float nz = normal.z;

    const float ax = ny * e2.z - nz * e2.y;
    const float ay = nz * e2.x - nx * e2.z;
    const float az = nx * e2.y - ny * e2.x;
    const float bx = ny * e1.z - nz * e1.y;
    const float by = nz * e1.x - nx * e1.z;
    const float bz = nx * e1.y - ny * e1.x;
    const float det1 = e1.x * ax + e1.y * ay + e1.z * az;
    const float det2 = e2.x * bx + e2.y * by + e2.z * bz;
    const bool valid = absolute(det1) > TRIANGLE_EPSILON && absolute(det2) > TRIANGLE_EPSILON;
    triangle->valid = valid;
    if (valid) {
        const float inverse1 = 1.0f / det1;
        const float inverse2 = 1.0f / det2;
        triangle->weight1 = Float4A(ax * inverse1, ay * inverse1, az * inverse1, 0.0f);
        triangle->weight2 = Float4A(bx * inverse2, by * inverse2, bz * inverse2, 0.0f);
    } else {
        triangle->weight1 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        triangle->weight2 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    const Float4A &p = triangle->corner0;
    triangle->plane = Float4A(nx, ny, nz, -(p.x * nx + p.y * ny + p.z * nz));
}
