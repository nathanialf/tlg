/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_types.h"

/* derived names: the path's points emptied: in mode 1 every point taken out
 * and the block they share (the first) freed with delete[], then mode 0; in
 * mode 0 each point taken out and deleted (FUN_00516350, FUN_0051afa0) */
void FUN_005154c0(Object016ab1d8 *path) /* derived name */
{
    if (path->pointsMode == 1) {
        if (PathPoint0051b980 *block = path->head280) {
            while (PathPoint0051b980 *point = path->head280)
                path->removePoint(point);
            delete[] block;
        }
        path->pointsMode = 0;
    } else if (path->pointsMode == 0) {
        while (PathPoint0051b980 *point = path->head280) {
            path->removePoint(point);
            delete point;
        }
    }
}

/* derived names: `count` points made from the table's first heap and put on
 * the list: in mode 1 as one block, the path's mode becoming 1; in mode 0
 * each its own (FUN_005155c0, FUN_00516950) */
void FUN_00516460(Object016ab1d8 *path, unsigned count, const int &mode) /* derived name */
{
    ThreadHeapScope05943280 scope(D_5943280[0].get());
    if (mode == 1) {
        PathPoint0051b980 *points = new PathPoint0051b980[count];
        for (unsigned i = 0; i < count; ++i)
            path->appendPoint(&points[i]);
        path->pointsMode = 1;
    } else if (mode == 0) {
        for (unsigned i = 0; i < count; ++i)
            path->appendPoint(new PathPoint0051b980);
    }
}
