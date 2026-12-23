/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00952820.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived name: the point under x and z (leaf_0136afd0.cpp) */
Float4A FUN_008f0180(void *object, float x, float z); /* derived name */

static inline Float4A conjugate(const Float4A &q) /* derived name */
{
    return Float4A(-q.x, -q.y, -q.z, q.w);
}

/* derived name: the product of two rotations, first then second (as FUN_013439c0's lanes) */
static inline Float4A product(const Float4A &a, const Float4A &b)
{
    return Float4A(a.x * b.w + a.w * b.x - a.z * b.y + a.y * b.z,
                   a.y * b.w + a.z * b.x + a.w * b.y - a.x * b.z,
                   a.z * b.w - a.y * b.x + a.x * b.y + a.w * b.z,
                   a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z);
}

/* derived names: the point on a water target's surface over a point (the
 * function the pointer at 0x57adf68 holds, leaf_0092cc60.cpp): the point
 * placed by the surface's axes and position (x and z only), the surface's
 * point there (FUN_008f0180) turned by the surface's rotation, its w kept;
 * the y axis (the constant at 0x15358b0) when the target has no active surface */
// NONMATCHING: 65/103, 452 bytes against 451 (round 2206E, 2 compiles): the turn is conjugate(q) *
// v * q: every product and its operand order are the base's (q.x * x alone rotation first,
// 0x136b114). Left: the order of the terms in the sums. The base's (0x136b0fb to 0x136b183: y the
// term w * y last, then z * x + w * y - x * z + y * w and z * w + w * z + x * y - y * x) are the
// ties of the lanes written w * x + x * w + y * z - z * y, w * y - x * z + y * w + z * x,
// w * z + x * y - y * x + z * w (not compiled).
Float4 FUN_0136b000(Object016b8db8 *target, const Float4A &point) /* derived name */
{
    Target016b8db8 *owner = target->unknown38;
    if (owner && owner->unknown30) {
        const Object016b85e0 *surface = owner->node;
        if (surface) {
            const float x = point.x * surface->worldMatrix.rows[0].x +
                            point.y * surface->worldMatrix.rows[1].x +
                            point.z * surface->worldMatrix.rows[2].x +
                            surface->worldMatrix.rows[3].x;
            const float z = point.x * surface->worldMatrix.rows[0].z +
                            point.y * surface->worldMatrix.rows[1].z +
                            point.z * surface->worldMatrix.rows[2].z +
                            surface->worldMatrix.rows[3].z;
            const Float4A found = FUN_008f0180(target, x, z);
            const Float4A &rotation = surface->unknown140.xyzw;
            const Float4A turned = product(
                product(conjugate(rotation), Float4A(found.x, found.y, found.z, 0.0f)), rotation);
            return Float4(turned.x, turned.y, turned.z, found.w);
        }
    }
    return Float4(0.0f, 1.0f, 0.0f, 0.0f);
}
