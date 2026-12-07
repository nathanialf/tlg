/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_object016ab1d8.h"
#include "tlg_math.h"
#include "tlg_simd.h"

static const float EPSILON = 1e-5f; /* derived name */

/* derived name: the distance along a path's points from `point` to where
 * the position (x, y, z) projects onto it: each segment's length added
 * while the position projects past its end, the projection onto the
 * segment where it falls within it; 0 for no point or none after it, and
 * the walk ends where the position projects before a segment's start */
// NONMATCHING: 8/103, 430 bytes for 444: the divisor chosen as a vector (ones or the splat length) gives
// the base's branch (`vmovaps ones; jb; vpermilps`) and its `vrcpps` step; left: the compare made twice
// (the base's pointer select reuses the branch's flags), the axis lanes read as `or rdi, 4` (the base
// `[rdi + 4]`: its axis not known 16-aligned), the next point's w read in the insert (the base loads it
// with the others), the previous point's x spilled in the base, the arguments' slots.
float FUN_0051e500(const PathPoint0051b980 *point, float x, float y, float z)
{
    float distance = 0.0f;
    if (!point)
        return distance;
    float fromX = point->point.x;
    float fromY = point->point.y;
    float fromZ = point->point.z;
    for (const PathPoint0051b980 *next = point->next0; next; next = next->next0) {
        const float dx = next->point.x - fromX;
        const float dy = next->point.y - fromY;
        const float dz = next->point.z - fromZ;
        const float length = sqrtf(dx * dx + dy * dy + dz * dz);
        const Vec4 divisor = length < EPSILON ? _mm_set1_ps(1.0f) : _mm_set1_ps(length);
        const Vec4 direction = _mm_setr_ps(dx, dy, dz, next->point.w) / divisor;
        const Vec4 zero = _mm_setzero_ps();
        const Vec4 &axis = length < EPSILON ? zero : direction;
        const float along =
            (x - fromX) * lane(axis, 0) + (y - fromY) * lane(axis, 1) + (z - fromZ) * lane(axis, 2);
        if (along <= 0.0f)
            break;
        if (along <= length) {
            distance += along;
            break;
        }
        distance += length;
        fromX = next->point.x;
        fromY = next->point.y;
        fromZ = next->point.z;
    }
    return distance;
}
