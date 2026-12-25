/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_path00b0bbf0.h"

/* within reach of the point's start (reach capped at half its length) the
 * direction turns towards the neighbour on the forward side, within reach of
 * its end towards the other one, by as much as the distance from that end
 * falls short of the reach; the half-way direction of the two and the blend
 * are each made unit length (zero when too short) */
// NONMATCHING: 33/106, 475 bytes for 477: from the blend on, scheduling and
// registers: the base takes the direction's lanes out one at a time in x, y,
// z order (`vmovd ecx, xmm0; vmovd xmm5, ecx` before the x sum), here all
// three first and y's sum first; the first unit length's zero default
// (`vxorps xmm6`) set before its branch in the base
void FUN_007a5d90(float *out, const PathPoint00b0bbf0 *path, int index, int forward, unsigned mask,
                  float reach, float distance)
{
    const PathPoint00b0bbf0 &point = path[index];
    const float half = point.length * 0.5f;
    const float range = reach < half ? reach : half;
    const float left = point.length - distance;
    const Float4 result = point.direction.unaligned();
    out[0] = result.x;
    out[1] = result.y;
    out[2] = result.z;
    out[3] = result.w;
    if (distance >= range && left >= range)
        return;
    const int side = range > distance ? forward : !forward;
    int neighbour;
    if (side) {
        if (!point.hasNext)
            return;
        neighbour = point.next;
    } else {
        if (!point.hasPrevious)
            return;
        neighbour = point.previous;
    }
    if (neighbour == -1)
        return;
    const PathPoint00b0bbf0 &other = path[neighbour];
    if (mask && !(other.flags & mask))
        return;
    const float near = range > distance ? distance : left;
    const float share = 1.0f - near / range;
    const float weight = share < 0.0f ? 0.0f : (share < 1.0f ? share : 1.0f);
    const float epsilon = 1e-5f;
    float sx = result.x + other.direction.x;
    float sy = result.y + other.direction.y;
    float sz = result.z + other.direction.z;
    float lengthSquared = sx * sx + sy * sy + sz * sz;
    float scale = lengthSquared - epsilon * epsilon > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    sx = result.x + (sx * scale - result.x) * weight;
    sy = result.y + (sy * scale - result.y) * weight;
    sz = result.z + (sz * scale - result.z) * weight;
    lengthSquared = sx * sx + sy * sy + sz * sz;
    scale = lengthSquared - epsilon * epsilon > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    out[0] = sx * scale;
    out[1] = sy * scale;
    out[2] = sz * scale;
    out[3] = result.w;
}
