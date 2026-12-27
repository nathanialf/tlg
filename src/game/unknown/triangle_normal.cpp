/* src/game/unknown/triangle_normal.cpp: the plane of a triangle, the sum of its corners and a direction
 * turned about (tlg_game_trianglenormal.h). derived names */
#include "tlg_game_axes_data.h"
#include "tlg_game_trianglenormal.h"

Vector01063ac0 trianglePlane(Float4Data a, Float4Data b, Float4Data c) /* derived name */
{
    /* the edges from a, made in the two points handed over: a's lane is read ahead of b's, which then
     * takes the register of b's upper half (0x21e560, 0x133a98a, 0x133b77a, 0x133b875). That they are
     * made in place is inferred from that order */
    b.x -= a.x;
    b.y -= a.y;
    b.z -= a.z;
    c.x -= a.x;
    c.y -= a.y;
    c.z -= a.z;
    Vector01063ac0 normal(b.y * c.z - b.z * c.y, b.z * c.x - b.x * c.z, b.x * c.y - b.y * c.x,
                          0.0f);
    normal.normalize();
    return Vector01063ac0(normal.x, normal.y, normal.z,
                          -(normal.x * a.x + normal.y * a.y + normal.z * a.z));
}

Float4A &operator+=(Float4A &sum, const Vector01063ac0 &by)
{
    sum.x += by.x;
    sum.y += by.y;
    sum.z += by.z;
    return sum;
}

Float4A towards(const Float4Data &direction, bool asItIs)
{
    /* x, y and z of the one chosen (0xa69cd6 to 0xa69cfc in FUN_00a698e0), w of the direction itself,
     * read once behind them (0xa69d09) */
    const Float4A way = asItIs ? Float4A(direction) : -direction;
    return Float4A(way.x, way.y, way.z, direction.w);
}
