/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016c7948.h"

/* slot 8 of the graph (tlg_game_object016c7948.h) and of seven classes over
 * it (0x16a8830, 0x16a89f8, 0x16aaf60, 0x16ab140, 0x16ac180, 0x16c7608 and
 * 0x16cb520): the graph added to the manager's array, a tail call */
void Object016c7948::slot8()
{
    D_57c9390->pathManager()->FUN_00829210(this);
}
