/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_object016ab1d8.h"
#include "tlg_math.h"

static const float EPSILON = 1e-5f; /* derived name */

/* derived name: the distance along a path's points from `point` to where
 * the position (x, y, z) projects onto it: each segment's length added
 * while the position projects past its end, the projection onto the
 * segment where it falls within it; 0 for no point or none after it, and
 * the walk ends where the position projects before a segment's start */
// NONMATCHING: 7/103, 455 bytes for 444: the divisor's choice of 1 or the length is a scalar select here
// (`vcmpltss; vandnps; vandps; vorps`, then the splat) where the base chooses between the vector of
// ones and the splat length with a branch (`vmovaps xmm12, ones; jb; vpermilps xmm12`: a select of
// vectors); the dividing written in an `if` keeps a branch around the division (446 bytes); a
// Float4A of ones or the length folds back to the scalar select. Then the previous point's
// registers and the projection's operand order.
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
        const float scale = length < EPSILON ? 1.0f : length;
        const Float4A direction(dx / scale, dy / scale, dz / scale, next->point.w / scale);
        const Float4A zero(0.0f, 0.0f, 0.0f, 0.0f);
        const Float4A &axis = length < EPSILON ? zero : direction;
        const float along = (x - fromX) * axis.x + (y - fromY) * axis.y + (z - fromZ) * axis.z;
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
