/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"
#include "tlg_hks.h"

/* derived names: the script's Guide_SetGuideNum(size) (leaf_00875980.cpp
 * passes the guide): the guide emptied (FUN_00b127e0 with false), then,
 * for a first argument that is not 0, room made for that many entries
 * (+0x20: `cmp [r15+0x2c], eax; jae`, the plain reallocation), and for a
 * second argument that is not 0 the arrays at +0x38 made that many, each
 * empty (the reallocation through the owner the block's header names) */
void FUN_00b15480(Object016b4ce0 *self, lua_State *state)
{
    FUN_00b127e0(self, false);
    const unsigned entries = toNumber(state, 1);
    if (entries)
        self->entries.reserve(entries);
    const unsigned arrays = toNumber(state, 2);
    if (arrays)
        self->arrays38.resizeOwned(arrays);
}
