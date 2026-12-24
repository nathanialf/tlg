/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_triangle0021e060.h"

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

/* where the way between two points meets the plane of a triangle, and whether that place is inside the triangle.
 * With frontOnly the way must go from the plane's front to its back */
int FUN_0021e060(const Vector01063ac0 *a, const Vector01063ac0 *b, const Vector01063ac0 *c,
                 const Vector01063ac0 *plane, const Float4A *from, const Float4A *to, Float4A *met,
                 int frontOnly)
{
    /* the lanes of both ends, all taken ahead of the plane's w (0x21e064 to 0x21e090) */
    const float fromX = from->x;
    const float toX = to->x;
    const float fromY = from->y;
    const float toY = to->y;
    const float fromZ = from->z;
    const float toZ = to->z;
    /* the place in the plane: it begins as the end, whose last lane it keeps, copied as a whole
     * word (0x21e095, 0x21e347) */
    Float4A point = *to;
    const float fromHeight = fromX * plane->x + fromY * plane->y + fromZ * plane->z + plane->w;
    const float toHeight = toX * plane->x + toY * plane->y + toZ * plane->z + plane->w;
    /* taken behind the heights and ahead of the first test: INFERRED from the registers of the way
     * and the range (0x21e139 to 0x21e146), which are the base's with it here, and neither with it
     * ahead of the heights nor with it behind the range */
    const Float4A way(toX - fromX, toY - fromY, toZ - fromZ, 0.0f);
    if (frontOnly) {
        if (fromHeight < 0.0f || toHeight > 0.0f)
            return 0;
    } else if (fromHeight * toHeight >= 0.0f) {
        return 0;
    }

    /* the start itself, whose last lane is loaded only here (0x21e11b), or the start moved along the
     * way. How far it moves is a value of its own, its three lanes made ahead of the three sums
     * (0x21e17d to 0x21e186, 0x21e18b to 0x21e193): INFERRED from the way's registers, which are the
     * base's (0x21e139, 0x21e142, 0x21e146) with it and not without. The sums name the product first */
    if (fromHeight == 0.0f) {
        point = *from;
    } else {
        const float range = toHeight - fromHeight;
        /* the test is for a way that lies along the plane: INFERRED from the registers behind it. Which
         * of the first corner and the first side gives its register up (0x21e1ef, 0x21e23f) follows
         * from how often the compiler takes each part to run, and an equality is taken as likely */
        float part;
        if (range == 0.0f) {
            part = 0.0f;
        } else {
            if (fromHeight >= 0.0f)
                part = 1.0f / (fromHeight - toHeight);
            else
                part = -1.0f / range;
            part *= fromHeight;
        }
        const Float4A step(way.x * part, way.y * part, way.z * part, 0.0f);
        point.x = step.x + fromX;
        point.y = step.y + fromY;
        point.z = step.z + fromZ;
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
