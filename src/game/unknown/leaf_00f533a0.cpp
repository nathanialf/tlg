/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include <float.h>

/* derived names: how far along a ray (origin o, direction d) it meets the
 * triangle a, b, c, either side counted (the determinant's sign picks the
 * side's tests), or -FLT_MAX for a miss: the ray and the three corners as
 * fifteen floats, the last seven on the stack. Two other units hold a copy
 * of these bytes (0x1063bc0, 0x1214760), each called from its own unit. */
// NONMATCHING: 2/128, 602 bytes against 588 (1 compile). The base's products put the later-loaded
// operand first (tx * px with t read in the determinant's branch, where this build has py * ty) and
// its sums follow: Reassociate ranked t above p, which float arguments in this order cannot give
// (an argument's rank is its position). The fifteen floats are the link's ArgumentPromotion of
// five vectors taken by reference by a function local to its unit (docs/NOTES.md, 0x98d9f0 and
// 0xf52d40: the same class), so the body is equal only once its one caller FUN_00f48730 (18381
// bytes, unwritten) is in the unit.
float FUN_00f533a0(float ox, float oy, float oz, float dx, float dy, float dz, float ax, float ay,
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
    const float det = px * e1x + py * e1y + pz * e1z;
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
