/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00abc3b0.h"
#include "tlg_game_object016a9a38.h"

/* derived name: FUN_00abc3b0, the constructor: the fields cleared, then
 * both slots emptied */
Object00abc3b0::Object00abc3b0(Object016a9a38 *owner) : owner(owner), unknown48(0), unknownA0(0)
{
    slot50.reset();
    slot78.reset();
}
