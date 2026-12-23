/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_object016aa1b0.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the point of the segment from `from` toward `to` that lies as far along it as the
 * place asked for does (never past its end), and the place's distance from it over the ground */
static inline void nearestOnSegment(float x, float z, const Float4A &from, const Float4A &to,
                                    SoldierTargetCondor::Nearest004b3310 *nearest)
{
    const float dx = to.x - from.x;
    const float dy = to.y - from.y;
    const float dz = to.z - from.z;
    const float length = sqrtf(dx * dx + dy * dy + dz * dz);
    const float unitX = dx / length;
    const float unitY = dy / length;
    const float unitZ = dz / length;

    const float px = x - from.x;
    const float pz = z - from.z;
    const float reach = sqrtf(px * px + pz * pz);
    const float towardX = px / reach;
    const float towardZ = pz / reach;

    const float along = std::min(std::max(unitX * towardX + unitZ * towardZ, 0.0f), 1.0f);
    const float step = std::min(along * reach, length);
    nearest->point =
        Float4A(from.x + unitX * step, from.y + unitY * step, from.z + unitZ * step, from.w);
    const float restX = x - nearest->point.x;
    const float restZ = z - nearest->point.z;
    nearest->distance = sqrtf(restX * restX + restZ * restZ);
    nearest->side = unitX * towardZ - unitZ * towardX;
    nearest->along = along;
}

/* the nearer of the two segments' answers (entries 1 to 0 and 2 to 1), its place along the
 * segment 1 less on the second */
// NONMATCHING: first text, not worked yet.
void SoldierTargetCondor::FUN_004b3310(float x, float z, Nearest004b3310 *nearest) const
{
    Nearest004b3310 first;
    Nearest004b3310 second;
    nearestOnSegment(x, z, entries[1].point, entries[0].point, &first);
    nearestOnSegment(x, z, entries[2].point, entries[1].point, &second);
    if (first.distance > second.distance) {
        *nearest = second;
        nearest->along = std::max(second.along, 0.0f) - 1.0f;
    } else {
        *nearest = first;
        nearest->along = std::max(first.along, 0.0f);
    }
}
