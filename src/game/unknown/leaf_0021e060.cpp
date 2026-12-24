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
 * 0x21e243 to 0x21e284 and 0x21e2c5 to 0x21e305). The product is a value of its own, all of it made
 * ahead of the plane's lanes, as trianglePlane() has it: INFERRED from the registers of the third
 * (0x21e2c5 to 0x21e2f1) and of the second corner's lanes (0x21e1dd, 0x21e1e6), which are the
 * base's with it and not without */
static inline float sideOf(const Vector01063ac0 &plane, const Float4A &a, const Float4A &b)
{
    const Float4A cross(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x, 0.0f);
    return plane.x * cross.x + plane.y * cross.y + plane.z * cross.z;
}

// NONMATCHING: 783 bytes of 748, registers alone. The second corner's z puts the first corner's y out of xmm7 where the
// base's puts the first side out of xmm1 (0x21e1ef, 0x21e23f): the two weigh 1.2228e-3 and 1.2255e-3 in the allocator.
// That the rest follows from this one choice is derived from the allocator's rules, not measured.
int FUN_0021e060(const Vector01063ac0 *a, const Vector01063ac0 *b, const Vector01063ac0 *c,
                 const Vector01063ac0 *plane, const Float4A *from, const Float4A *to, Float4A *met,
                 int frontOnly)
{
    /* taken ahead of the heights: inferred from the start's lane loaded before the end's (0x21e064,
     * 0x21e06e), which every text with the way here has and none with the way in its arm */
    const Float4A way(to->x - from->x, to->y - from->y, to->z - from->z, 0.0f);
    /* the place in the plane: it begins as the end, whose last lane it keeps, copied as a whole
     * word (0x21e095, 0x21e347) */
    Float4A point = *to;
    const float fromHeight = heightOver(*from, *plane);
    const float toHeight = heightOver(*to, *plane);
    if (frontOnly) {
        if (fromHeight < 0.0f || toHeight > 0.0f)
            return 0;
    } else if (fromHeight * toHeight >= 0.0f) {
        return 0;
    }

    /* the start itself, whose last lane is loaded only here (0x21e11b), or the start moved along the
     * way. The three sums name the product first (0x21e18a to 0x21e192), so the start's lanes are
     * taken once, ahead of the part, and not loaded again behind it */
    if (fromHeight == 0.0f) {
        point = *from;
    } else {
        const Float4A start = *from;
        const float range = toHeight - fromHeight;
        float part = 0.0f;
        if (range != 0.0f) {
            if (fromHeight >= 0.0f)
                part = 1.0f / (fromHeight - toHeight);
            else
                part = -1.0f / range;
            part *= fromHeight;
        }
        point.x = way.x * part + start.x;
        point.y = way.y * part + start.y;
        point.z = way.z * part + start.z;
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
