/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object00cffd30.h"

/* derived name: the destructor of FUN_00cff180's function-local static at
 * 0x5946d88 (registered with __cxa_atexit at 0xcff1e5): the two
 * direct-memory blocks given back (tlg_game_object00cffd30.h) */
Object00cffd30::~Object00cffd30()
{
    release();
}
