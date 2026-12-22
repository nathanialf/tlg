/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8830.h"

/* derived name: slot 16 of the vtables at 0x16a8830 and 0x16c7608: the first edge
 * of the name taken out, then the nodes' lists of their edges made again; 1
 * when there was one */
int Object016c7608::removeEdgeNamed(const char *string)
{
    int found = Object016c7948::removeEdgeNamed(string);
    FUN_0134d0e0();
    return found;
}
