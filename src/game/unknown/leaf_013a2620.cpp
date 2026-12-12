/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b8300.h"

/* FUN_013a2620 clears the words (one 16-byte store) and the int, then
 * empties the array and gives its block back (clear(0) in line). */
NOINLINE void Part013a2620::FUN_013a2620()
{
    unknown0 = 0;
    unknown8 = 0;
    unknown10 = 0;
    records.clear(0);
}
