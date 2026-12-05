/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"

/* derived name: the constructor (its creator FUN_00872a80 builds the
 * object at +0x98 of its own): the references null, the arrays empty with
 * their owner's index and their lock free, the flags and the level
 * cleared, then FUN_00b127e0 with 0 (a tail call) */
Object016b4ce0::Object016b4ce0()
    : unknown8(0), unknown9(0), fadeB8(), holdingF0(false), level110(0), unknown114(0)
{
    FUN_00b127e0(this, 0);
}
