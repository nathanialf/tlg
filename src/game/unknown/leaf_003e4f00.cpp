/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_mesh00912740.h"
#include "tlg_game_object0134b370.h"

static inline float magnitudeOf(float d) /* derived name */
{
    return d > 0.0f ? d : -d;
}

static inline float largerOf(float a, float b) /* derived name */
{
    return a > b ? a : b;
}

/* FUN_003e4f00 (called by FUN_0041c7c0 at 0x41cdf1 and 0x41d12f with the
 * walker's mesh at +0x118 and its query at +0x120): the query's two ends,
 * its radius 0.2, the two boxes about the ends (each lane the mesh's extent
 * or the end's distance from the mesh's centre plus 3, the larger, w the
 * extent's), the int at +0x44 cleared, then the search. The centre and the
 * extent are copies: each lane is read once (the extent's at 0x3e4f3f,
 * 0x3e4fc7, 0x3e4fe2 and 0x3e4f47) and kept in a register for both boxes,
 * w across the first box's stores (0x3e502f, 0x3e5041) */
// NONMATCHING: 335 bytes for 336, every value the base's. Left: the order the allocator gets differs in the
// centre's three lanes (the base's registers ask for z, y, x) and in one pair (the base takes y's first
// difference, 0x3e4f55, ahead of x's second); the 3's register (xmm9, the zero's) and all behind it follow.
void Object0134b370::search(Mesh00912740 *mesh, Object0134b370 *query, const Float4A &from,
                            const Float4A &to) /* derived name */
{
    query->unknown10 = from;
    query->unknown20 = to;
    query->unknown70 = 0.2f;
    const Float4A extent(mesh->extent);
    const Float4A center(mesh->center);
    const Float4A nearOffset = from - center;
    const Float4A farOffset = to - center;
    const float nearX = magnitudeOf(nearOffset.x);
    const float nearY = magnitudeOf(nearOffset.y);
    const float nearZ = magnitudeOf(nearOffset.z);
    const float farX = magnitudeOf(farOffset.x);
    const float farY = magnitudeOf(farOffset.y);
    const float farZ = magnitudeOf(farOffset.z);
    query->unknown50.set(largerOf(extent.x, nearX + 3.0f), largerOf(extent.y, nearY + 3.0f),
                         largerOf(extent.z, nearZ + 3.0f), extent.w);
    query->unknown60.set(largerOf(extent.x, farX + 3.0f), largerOf(extent.y, farY + 3.0f),
                         largerOf(extent.z, farZ + 3.0f), extent.w);
    query->unknown44 = 0;
    FUN_00912740(mesh, query);
}
