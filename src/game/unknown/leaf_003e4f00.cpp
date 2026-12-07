/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0134b370.h"

/* derived names: the navigation mesh FUN_00912740 searches, as FUN_003e4f00
 * reads it: its extent at +0x100 (w an int-sized lane copied whole) and its
 * centre at +0x120 */
struct Mesh00912740 { /* derived name */
    u8 unknown0[0x100];
    Float4A extent; /* +0x100 */
    u8 unknown110[0x10];
    Float4A center; /* +0x120 */
};

void FUN_00912740(Mesh00912740 *mesh, Object0134b370 *query); /* derived name */

static inline float distanceOf(float a, float b) /* derived name */
{
    float d = a - b;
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
 * extent's), the int at +0x44 cleared, then the search */
// NONMATCHING: 330 bytes for 336, every instruction the base's kind and every store the base's in
// its order; left: scheduling and registers of the six distances, adds and maxes (the base keeps
// zero in xmm9, loads the extent's x before the w and its y and z late, and adds and maxes the
// first end's y last). The values computed by stage, distances then adds then maxes, came
// closest (per-lane boxes 335 bytes, 9/66). 3 compiles (round 1475B).
void Object0134b370::search(Mesh00912740 *mesh, Object0134b370 *query, const Float4A &from,
                            const Float4A &to) /* derived name */
{
    query->unknown10 = from;
    query->unknown20 = to;
    query->unknown70 = 0.2f;
    const Float4A center(mesh->center);
    float nearX = distanceOf(from.x, center.x);
    float nearY = distanceOf(from.y, center.y);
    float nearZ = distanceOf(from.z, center.z);
    float farX = distanceOf(to.x, center.x);
    float farY = distanceOf(to.y, center.y);
    float farZ = distanceOf(to.z, center.z);
    nearX += 3.0f;
    nearY += 3.0f;
    nearZ += 3.0f;
    farX += 3.0f;
    farY += 3.0f;
    farZ += 3.0f;
    const Float4A extent(mesh->extent);
    query->unknown50.set(largerOf(extent.x, nearX), largerOf(extent.y, nearY),
                         largerOf(extent.z, nearZ), extent.w);
    query->unknown60.set(largerOf(extent.x, farX), largerOf(extent.y, farY),
                         largerOf(extent.z, farZ), extent.w);
    query->unknown44 = 0;
    FUN_00912740(mesh, query);
}
