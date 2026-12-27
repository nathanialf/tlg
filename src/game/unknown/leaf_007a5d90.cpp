/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_unitdirection.h"

/* within reach of the point's start (reach capped at half its length) the
 * direction turns towards the neighbour on the forward side, within reach of
 * its end towards the other one, by as much as the distance from that end
 * falls short of the reach; the half-way direction of the two and the blend
 * are each made unit length (zero when too short) */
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
    /* how far it turns, worked out ahead of the search for the neighbour (its zero is one of its own,
     * 0x7a5e50, beside the lengths' at 0x7a5ea5) */
    const float near = range > distance ? distance : left;
    const float share = 1.0f - near / range;
    const float weight = share < 0.0f ? 0.0f : (share < 1.0f ? share : 1.0f);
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
    /* each read by its sum and by the blend (0x7a5e32, 0x7a5e4c, 0x7a5e79) */
    const float x = result.x;
    const float y = result.y;
    const float z = result.z;
    Float4A turned(x + other.direction.x, y + other.direction.y, z + other.direction.z, result.w);
    makeUnit(turned); /* the half-way direction (0x7a5e87 to 0x7a5edd) */
    turned.x = x + (turned.x - x) * weight;
    turned.y = y + (turned.y - y) * weight;
    turned.z = z + (turned.z - z) * weight;
    makeUnit(turned); /* the blend (0x7a5f05 to 0x7a5f53) */
    out[0] = turned.x;
    out[1] = turned.y;
    out[2] = turned.z;
    out[3] = turned.w; /* w stored again (0x7a5f65) */
}
