/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_directionto.h"
#include "tlg_game_record002db4b0.h"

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
