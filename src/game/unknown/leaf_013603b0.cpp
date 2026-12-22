/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb520.h"

/* derived name: slot 13 of the vtables at 0x16ac180 and 0x16cb520: a new edge
 * between two nodes, then the nodes' lists of their edges made again; the
 * edge's name */
const char *Object016cb520::slot13(Object016aea40 *from, Object016aea40 *to)
{
    const char *text = Object016c7948::slot13(from, to);
    FUN_0134d0e0();
    return text;
}
