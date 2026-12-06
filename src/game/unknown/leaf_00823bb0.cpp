/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7948.h"

/* derived name: slot 15 of the vtable at 0x16c7948 (and of the classes over
 * it): the edge at the index (read at the signed index) handed to
 * FUN_00822600, then its reference dropped and the edges after it moved
 * down */
void Object016c7948::removeEdge(int index)
{
    PathEdge.at(index).get()->FUN_00822600();
    PathEdge.removeAt(index);
}
