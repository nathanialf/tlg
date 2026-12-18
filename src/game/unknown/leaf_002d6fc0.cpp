/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record002db4b0.h"

/* derived name: the unit direction from one point of a path to the next
 * (none for two points closer than 1e-5: its square the product 1e-5f * 1e-5f
 * folded in float, 0xaedbe6fe negated at 0x14d3874, one unit below 1e-10f's
 * 0x2edbe6ff), the next point's w */
static inline Float4A directionTo(const Float4A &from, const Float4A &to)
{
    Float4A direction(to.x - from.x, to.y - from.y, to.z - from.z, to.w);
    const float lengthSquared =
        direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
    const float scale = lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    direction.x *= scale;
    direction.y *= scale;
    direction.z *= scale;
    return direction;
}

/* derived names: the points of a path made into the records FUN_002d8aa0
 * is given (the array emptied to room for one each): each record's point
 * the path's, its direction from the point before (the first point's toward
 * the second), its int at +0x44 set for the point `start` */
void FUN_002d6fc0(const Array05943280<Float4A> *path, Array05943280<Record002db4b0> *points,
                  int start) /* derived name */
{
    const int count = path->size();
    if (count < 2)
        return;
    points->clear(count);
    Record002db4b0 point;
    point.unknown0 = path->at(0);
    point.unknown10 = directionTo(path->at(0), path->at(1));
    point.unknown40 = 0;
    point.unknown44 = start == 0;
    points->push(point);
    for (int i = 1; i < count; ++i) {
        point.unknown0 = path->at(i);
        point.unknown10 = directionTo(path->at(i - 1), path->at(i));
        point.unknown40 = 0;
        point.unknown44 = i == start;
        points->push(point);
    }
}
