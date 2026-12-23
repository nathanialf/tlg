/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_object016ab1d8.h"

/* derived name: the distance along a path's points from `point` to where
 * the position (x, y, z) projects onto it: each segment's length added
 * while the position projects past its end, the projection onto the
 * segment where it falls within it; 0 for no point or none after it, and
 * the walk ends where the position projects before a segment's start */
// NONMATCHING: 17/103 raw, 84 of 101 aligned, 416 bytes for 444: the difference, the length, the one compare for
// both choices, the axis read through the chosen address and the two ends are the base's. Left: the base tests the
// next point again before it steps on (0x51e67e `test rcx, rcx; je`, then `mov rcx, [rcx]; test; jne`), folded away
// here; the next point's w loaded with its x, y and z (0x51e57f), here in the insert; its x spilled (0x51e594).
float FUN_0051e500(const PathPoint0051b980 *point, float x, float y, float z)
{
    float distance = 0.0f;
    for (; point; point = point->next0) {
        const PathPoint0051b980 *next = point->next0;
        if (!next)
            break;
        float length;
        const Float4 axis = directionBetween(point->point, next->point, length);
        const float along = (x - point->point.x) * axis.x + (y - point->point.y) * axis.y +
                            (z - point->point.z) * axis.z;
        if (along <= 0.0f)
            break;
        if (along <= length) {
            distance += along;
            break;
        }
        distance += length;
    }
    return distance;
}
