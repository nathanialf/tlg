/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_object016ab1d8.h"

/* derived name: the distance along a path's points from `point` to where
 * the position (x, y, z) projects onto it: each segment's length added
 * while the position projects past its end, the projection onto the
 * segment where it falls within it; 0 for no point or none after it, and
 * the walk ends where the position projects before a segment's start */
// NONMATCHING: 94 of 101 aligned, 441 bytes for 444: every load, test, constant and the spill are the base's. Left, one
// weight: the ones (0x51e54e) weigh 1.94e-3 for the allocator and y 1.99e-3; in the base the ones are the heavier, and
// the distance then lives in xmm13 (copied to xmm0 at 0x51e6ac). With one of the loop's four exits weighted to nothing
// by hand in the IR the code is the base's whole, 103 of 103; no source form for it is known yet.
float FUN_0051e500(const PathPoint0051b980 *point, float x, float y, float z)
{
    float distance = 0.0f;
    if (!point || !point->next0)
        return distance;
    float length;
    const PathPoint0051b980 *next = static_cast<const PathPoint0051b980 *>(point->next0);
    do {
        const Float4A to = next->point;
        const Float4 axis = directionBetween(point->point, to, length);
        const float along = (x - point->point.x) * axis.x + (y - point->point.y) * axis.y +
                            (z - point->point.z) * axis.z;
        if (along <= 0.0f)
            break;
        if (along <= length) {
            distance += along;
            break;
        }
        distance += length;
        point = static_cast<const PathPoint0051b980 *>(point->next0);
        if (!point)
            break;
        next = static_cast<const PathPoint0051b980 *>(point->next0);
    } while (next);
    return distance;
}
