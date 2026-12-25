/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_hit0021d210.h"

/* derived name: the way from a triangle's first corner to a point, the corner's last lane kept. The corner's three
 * lanes are read first, each into a register the three ways share (0x21d233, 0x21d23d, 0x21d24b ahead of 0x21d238,
 * 0x21d241, 0x21d250), as FUN_01166900 reads its own first point's */
template <class V> static inline Float4A wayFrom(const Vector01063ac0 &corner, const V &point)
{
    const float x = corner.x;
    const float y = corner.y;
    const float z = corner.z;
    return Float4A(point.x - x, point.y - y, point.z - z, corner.w);
}

/* derived name: the product of two ways' first three lanes (five in a row, 0x21d28d to 0x21d2fa) */
static inline float productOf(const Float4A &a, const Float4A &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

/* derived name: a corner by its weight, its last lane kept: the three products are made ahead of the first
 * store (0x21d34c to 0x21d35a, 0x21d36c to 0x21d38f, 0x21d39e to 0x21d3b9) */
static inline Float4A weighted(const Vector01063ac0 &corner, float weight)
{
    return Float4A(corner.x * weight, corner.y * weight, corner.z * weight, corner.w);
}

/* derived name: a point moved, its last lane kept (0x21d38f to 0x21d399, 0x21d3b9 to 0x21d3c3) */
static inline void movePoint(Float4A &point, const Float4A &way)
{
    point.x += way.x;
    point.y += way.y;
    point.z += way.z;
}

/* derived name: the direction from one corner to another (0x21d477 to 0x21d4ec, 0x21d4f0 to 0x21d560), the first
 * one's lanes read first (0x21d477, 0x21d480, 0x21d48a), as in FUN_01367e50 */
static inline Vector01063ac0 directionBetween(const Vector01063ac0 &from, const Vector01063ac0 &to)
{
    const float x = from.x;
    const float y = from.y;
    const float z = from.z;
    Vector01063ac0 direction(to.x - x, to.y - y, to.z - z, to.w);
    direction.normalize();
    return direction;
}

/* derived name: a point and a corner added, lane by lane (0x21d3d9 to 0x21d3e3, 0x21d3e8 to 0x21d3f2) */
static inline Float4A added(const Float4A &a, const Vector01063ac0 &b)
{
    return Float4A(a.x + b.x, a.y + b.y, a.z + b.z, a.w);
}

/* a hit filled from a triangle and a place on it: what was met, the place, how much of the second and of
 * the third corner it is, the place made again from those, the direction out of the triangle's middle to
 * its first corner, and its normal */
// NONMATCHING: 998 B of 998, 220 instructions of 220: registers and the order of reads (from 0x21d23d)
void FUN_0021d210(const Vector01063ac0 *corners, QuerySource013da830 *hit, void *component,
                  Object016b9108 *component8, const Hit00503860 &part, int index,
                  const Float4A *place)
{
    hit->component = static_cast<RigidBodyExt *>(component);
    hit->component8 = static_cast<Object01343880 *>(component8);
    hit->range = part; /* 16 bytes whole (0x21d21c, 0x21d221) */
    hit->unknown50 = index;
    hit->point = *place;

    /* the weights, from the products of the two sides and of the way to the place */
    const Float4A second = wayFrom(corners[0], corners[1]);
    const Float4A third = wayFrom(corners[0], corners[2]);
    const Float4A way = wayFrom(corners[0], *place);
    const float secondSquared = productOf(second, second);
    const float both = productOf(second, third);
    const float thirdSquared = productOf(third, third);
    const float alongSecond = productOf(way, second);
    const float alongThird = productOf(way, third);
    /* each weight divided by the denominator: both numerators stand ahead of the one 1.0f and the one division the
     * compiler makes of the two (0x21d302 to 0x21d31b, then 0x21d31f, 0x21d32b) */
    const float denominator = secondSquared * thirdSquared - both * both;
    const float secondWeight = (thirdSquared * alongSecond - both * alongThird) / denominator;
    const float thirdWeight = (secondSquared * alongThird - both * alongSecond) / denominator;
    hit->unknown54 = secondWeight;
    hit->unknown58 = thirdWeight;

    hit->unknown60 = weighted(corners[0], 1.0f - secondWeight - thirdWeight);
    movePoint(hit->unknown60, weighted(corners[1], secondWeight));
    movePoint(hit->unknown60, weighted(corners[2], thirdWeight));

    /* from the middle to the first corner: the sums, the thirds and the differences each three at a time
     * (0x21d3c8 to 0x21d40b) */
    const Float4A corner(corners[0].x, corners[0].y, corners[0].z, corners[0].w);
    const Float4A sum = added(added(corner, corners[1]), corners[2]);
    const Float4A middle(sum.x * (1.0f / 3.0f), sum.y * (1.0f / 3.0f), sum.z * (1.0f / 3.0f),
                         sum.w);
    Vector01063ac0 outward(corner.x - middle.x, corner.y - middle.y, corner.z - middle.z, corner.w);
    outward.normalize();
    hit->unknown40 = Float4A(outward.x, outward.y, outward.z, outward.w);

    const Vector01063ac0 toSecond = directionBetween(corners[0], corners[1]);
    const Vector01063ac0 toThird = directionBetween(corners[0], corners[2]);
    Vector01063ac0 normal(toSecond.y * toThird.z - toSecond.z * toThird.y,
                          toSecond.z * toThird.x - toSecond.x * toThird.z,
                          toSecond.x * toThird.y - toSecond.y * toThird.x, 0.0f);
    normal.normalize();
    hit->unknown30 = Float4A(normal.x, normal.y, normal.z, normal.w);

    /* the last lanes of the two directions, set behind everything (0x21d5e7, 0x21d5ee) */
    hit->unknown30.w = 1.0f;
    hit->unknown40.w = 1.0f;
}
