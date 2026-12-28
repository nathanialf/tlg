/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab238.h"

/* FUN_01357c80: the object reset, then its three arrays of names emptied,
 * their blocks kept */
void Member01354fe0::FUN_01357c80()
{
    FUN_01356e90();
    names410.removeAll();
    names428.removeAll();
    names440.removeAll();
}
