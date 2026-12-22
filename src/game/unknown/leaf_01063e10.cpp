/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_segment00f51880.h"

/* derived names: the point moved to the nearest point of the segment from
 * `start` to the end (x, y, z): the segment's parameter of the point,
 * clamped to [0, 1], taken along it, w kept from the start; the start itself
 * for a segment of no length (called by FUN_0105f430) */
void FUN_01063e10(Float4A &point, const Float4A &start, float x, float y,
                  float z) /* derived name */
{
    const Float4A from(start);
    Float4A along(x - from.x, y - from.y, z - from.z, 0.0f);
    const float length2 = along.x * along.x + along.y * along.y + along.z * along.z;
    if (fabsf(length2) > 1e-10f) {
        const float px = from.x - point.x;
        const float py = from.y - point.y;
        const float pz = from.z - point.z;
        const float t = -((px * along.x + py * along.y + pz * along.z) / length2);
        scaleBy(along, clampTo(t, 0.0f, 1.0f));
        point = movedBy(start, along);
    } else {
        point = start;
    }
}
