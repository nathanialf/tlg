/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_segment00f51880.h"

/* derived names: moves point to the nearest point of the segment from start
 * to the end (ex, ey, ez), the fourth word start's, and returns how far it
 * moved; a segment whose squared length is not above 1e-10 puts point on
 * start. The part of the way is the negated projection of start - point,
 * clamped to 0..1. This unit's copy of FUN_00f51880. */
float FUN_00f85810(Float4A &point, const Float4A &start, float ex, float ey,
                   float ez) /* derived name */
{
    const Float4A from(start);
    Float4A along(ex - from.x, ey - from.y, ez - from.z, 0.0f);
    const float length2 = along.x * along.x + along.y * along.y + along.z * along.z;
    if (fabsf(length2) <= 1e-10f)
        return moveTo(point, start);
    const Float4A old(point);
    const float px = from.x - old.x;
    const float py = from.y - old.y;
    const float pz = from.z - old.z;
    const float t = -((px * along.x + py * along.y + pz * along.z) / length2);
    scaleBy(along, clampTo(t, 0.0f, 1.0f));
    return moveTo(point, movedBy(start, along));
}
