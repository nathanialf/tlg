/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_types.h"

/* derived names: where along the ray from the origin (ox, oy, oz) in the
 * direction (dx, dy, dz) it meets the triangle (a, b, c), from either side,
 * in units of the direction; -FLT_MAX when it misses or lies in the
 * triangle's plane (the edges' and the barycentric tests of Moller and
 * Trumbore). Called twice by FUN_00989e20. */
// NONMATCHING: 2/128, 602 bytes against 588 (round 674B). The sums' orders: the base adds x and y first in det and u,
// x and z first in v and the distance, where Reassociate's argument ranks (BuildRankMap, Reassociate.cpp:279) put
// the z products of det and u and the y products of v and the distance deepest here. Lead (a hypothesis): the
// function is a static of FUN_00989e20's unit taking five vectors by reference, made scalars by ArgumentPromotion
// at the link; its sums ranked at the unit stage by the order of the vectors' loads.
float FUN_0098d9f0(float ox, float oy, float oz, float dx, float dy, float dz, float ax, float ay,
                   float az, float bx, float by, float bz, float cx, float cy,
                   float cz) /* derived name */
{
    const float e2x = cx - ax;
    const float e2y = cy - ay;
    const float e2z = cz - az;
    const float px = dy * e2z - dz * e2y;
    const float py = dz * e2x - dx * e2z;
    const float pz = dx * e2y - dy * e2x;
    const float e1x = bx - ax;
    const float e1y = by - ay;
    const float e1z = bz - az;
    const float det = e1x * px + e1y * py + e1z * pz;
    float qx, qy, qz;
    if (det > 0.0f) {
        const float tx = ox - ax;
        const float ty = oy - ay;
        const float tz = oz - az;
        const float u = tx * px + ty * py + tz * pz;
        if (u < 0.0f || u > det)
            return -FLT_MAX;
        qx = ty * e1z - tz * e1y;
        qy = tz * e1x - tx * e1z;
        qz = tx * e1y - ty * e1x;
        const float v = dx * qx + dy * qy + dz * qz;
        if (v < 0.0f || u + v > det)
            return -FLT_MAX;
    } else if (det < 0.0f) {
        const float tx = ox - ax;
        const float ty = oy - ay;
        const float tz = oz - az;
        const float u = tx * px + ty * py + tz * pz;
        if (u > 0.0f || u < det)
            return -FLT_MAX;
        qx = ty * e1z - tz * e1y;
        qy = tz * e1x - tx * e1z;
        qz = tx * e1y - ty * e1x;
        const float v = dx * qx + dy * qy + dz * qz;
        if (v > 0.0f || u + v < det)
            return -FLT_MAX;
    } else {
        return -FLT_MAX;
    }
    return (e2x * qx + e2y * qy + e2z * qz) * (1.0f / det);
}
