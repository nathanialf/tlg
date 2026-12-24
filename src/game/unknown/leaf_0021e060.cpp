/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_triangle0021e060.h"

/* derived name: a point's height over a plane. The points' lanes are loaded ahead of the plane's
 * (0x21e06e and 0x21e074 ahead of 0x21e07a, 0x21e07f and 0x21e085 ahead of 0x21e08b) */
static inline float heightOver(const Float4A &point, const Vector01063ac0 &plane)
{
    return point.x * plane.x + point.y * plane.y + point.z * plane.z + plane.w;
}

/* derived name: the way from a point to a corner */
static inline Float4A wayTo(const Vector01063ac0 &corner, const Float4A &point)
{
    return Float4A(corner.x - point.x, corner.y - point.y, corner.z - point.z, corner.w);
}

/* derived name: on which side of the edge between two corners a point lies, from the ways to them:
 * their cross product against the plane's normal. In line three times (0x21e1dc to 0x21e23f,
 * 0x21e243 to 0x21e284 and 0x21e2c5 to 0x21e305) */
static inline float sideOf(const Vector01063ac0 &plane, const Float4A &a, const Float4A &b)
{
    return plane.x * (a.y * b.z - a.z * b.y) + plane.y * (a.z * b.x - a.x * b.z) +
           plane.z * (a.x * b.y - a.y * b.x);
}

// NONMATCHING: 768 bytes of 748. With registers masked nothing differs up to 0x21e159. The first loads take the end ahead of
// the start (the base the start first, 0x21e064, 0x21e06e); from 0x21e198 on the order of the ways to the corners and the
// registers differ, and the place's y is loaded again in both arms where the base does it once behind them (0x21e2b0).
int FUN_0021e060(const Vector01063ac0 *a, const Vector01063ac0 *b, const Vector01063ac0 *c,
                 const Vector01063ac0 *plane, const Float4A *from, const Float4A *to, Float4A *met,
                 int frontOnly)
{
    /* the place in the plane: it begins as the end, whose last lane it keeps (0x21e095). That the
     * end's height is taken of this copy is inferred from the order of the tests and of the
     * product (0x21e0e8, 0x21e0f2, 0x21e0fd) */
    Float4A point = *to;
    const float fromHeight = heightOver(*from, *plane);
    const float toHeight = heightOver(point, *plane);
    if (frontOnly) {
        if (fromHeight < 0.0f || toHeight > 0.0f)
            return 0;
    } else if (fromHeight * toHeight >= 0.0f) {
        return 0;
    }

    if (fromHeight == 0.0f) {
        point = *from;
    } else {
        const Float4A way(to->x - from->x, to->y - from->y, to->z - from->z, 0.0f);
        const float range = toHeight - fromHeight;
        float part = 0.0f;
        if (range != 0.0f) {
            if (fromHeight >= 0.0f)
                part = 1.0f / (fromHeight - toHeight);
            else
                part = -1.0f / range;
            part *= fromHeight;
        }
        point.x = way.x * part + from->x;
        point.y = way.y * part + from->y;
        point.z = way.z * part + from->z;
    }

    /* a bit for each edge the place is not inside of: it is in the triangle when all are alike. An
     * edge it lies on goes by the other one (0x21e28a, 0x21e29f) */
    const Float4A toA = wayTo(*a, point);
    const Float4A toB = wayTo(*b, point);
    const Float4A toC = wayTo(*c, point);
    const float sideAB = sideOf(*plane, toA, toB);
    const float sideBC = sideOf(*plane, toB, toC);
    unsigned sides = 0;
    if (sideAB <= 0.0f)
        sides |= 1;
    if (sideBC <= 0.0f)
        sides |= 2;
    if (sideAB == 0.0f)
        sides = sideBC <= 0.0f ? 3 : 0;
    else if (sideBC == 0.0f)
        sides = sideAB <= 0.0f ? 3 : 0;
    if (sides != 3 && sides != 0)
        return 0;

    const float sideCA = sideOf(*plane, toC, toA);
    if (sideCA != 0.0f) {
        if (sideCA <= 0.0f)
            sides |= 4;
        if (sides != 7 && sides != 0)
            return 0;
    }

    if (met)
        *met = point;
    return 1;
}
