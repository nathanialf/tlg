/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_treasure.h"
#include "tlg_hks.h"

/* derived names: the script C function "Treasure_Lua_DbgRemove" (registered
 * by FUN_00a27090): with one argument, the name it holds is removed from the
 * opened names, handed to FUN_00a1c730, and removed from the names at +0x68
 * (searched there twice: the found test, then the removal's own search).
 * Returns 0. */
int FUN_00a278a0(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 1) {
        Object016ce308 *treasure = D_57c9390->unknown108->PerpetualData.get();
        Name name = nameArgument(state, 1);
        const int opened = treasure->treasures.indexOf(name);
        if (opened >= 0)
            treasure->treasures.removeAt(opened);
        FUN_00a1c730(treasure, name.index);
        if (treasure->useTreasures.indexOf(name) >= 0)
            treasure->useTreasures.removeAt(treasure->useTreasures.indexOf(name));
    }
    return 0;
}

void handTreasureName(Name name)
{
    FUN_00a1c730(D_57c9390->unknown108->PerpetualData.get(), name.index);
}
