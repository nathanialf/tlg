/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00952820.h"
#include "tlg_math.h"

/* derived name: the point under x and z (leaf_0136afd0.cpp) */
Float4A FUN_008f0180(void *object, float x, float z); /* derived name */

/* derived names: the point on a water target's surface over a point (the
 * function the pointer at 0x57adf68 holds, leaf_0092cc60.cpp): the point
 * placed by the surface's axes and position (x and z only), the surface's
 * point there (FUN_008f0180) turned by the surface's rotation, its w kept;
 * the y axis (the constant at 0x15358b0) when the target has no active surface */
// NONMATCHING: the rotation's operand order only (451 bytes, the base's; round 1209D, 2 compiles):
// everything to the call and every instruction class after it are the base's; Reassociate orders
// each product and sum by the ranks of the loads (cookbook 6370), and the base's operands give the
// order q.y, q.z, q.w, then the point's x, then q.x, then its y and z (`vmulss xmm4, xmm0, xmm4`:
// q.x * x where every other q lane comes second), which neither the quaternion read first (this
// form) nor the point's lanes first reproduces.
Float4 FUN_0136b000(Object016b8db8 *target, const Float4A &point) /* derived name */
{
    Target016b8db8 *owner = target->unknown38;
    if (owner && owner->unknown30) {
        const Object009522e0_28 *surface = owner->unknown28;
        if (surface) {
            const float x = point.x * surface->axisX.x + point.y * surface->axisY.x +
                            point.z * surface->axisZ.x + surface->position.x;
            const float z = point.x * surface->axisX.z + point.y * surface->axisY.z +
                            point.z * surface->axisZ.z + surface->position.z;
            const Float4A found = FUN_008f0180(target, x, z);
            const float qx = surface->rotation.x;
            const float qy = surface->rotation.y;
            const float qz = surface->rotation.z;
            const float qw = surface->rotation.w;
            const float tx = found.x * qw + found.y * qz - found.z * qy;
            const float ty = found.y * qw + found.z * qx - found.x * qz;
            const float tz = found.z * qw + found.x * qy - found.y * qx;
            const float tw = qx * found.x + qy * found.y + qz * found.z;
            return Float4(tw * qx + tx * qw + ty * qz - tz * qy,
                          tw * qy + ty * qw + tz * qx - tx * qz,
                          tw * qz + tz * qw + tx * qy - ty * qx, found.w);
        }
    }
    return Float4(0.0f, 1.0f, 0.0f, 0.0f);
}
