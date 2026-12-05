/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_treasure.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: the script C function "Treasure_GetEquipEntityName"
 * (registered by FUN_00a27090): with one argument, the treasure among those
 * the state names at +0x50 whose name at +0x14 is the argument's name; its
 * name at +0x20 is pushed (the empty name's string when there is none) and 1
 * returned, else 0. */
// NONMATCHING: 40/137 at 499 bytes against 507 (single unit, round 798C): from the table's load on, the build keeps
// it in r15 where the base has r14, and the search's registers and frame (0x28 against 0x38) differ after it
int FUN_00a27ad0(lua_State *state) /* derived name */
{
    int results = 0;
    if (argumentCount(state) == 1) {
        TreasureTable05827190 *table = D_5827190;
        Name name = nameArgument(state, 1);
        Treasure05827190 *treasure = table->findEquipped(name);
        const NameTableEntry017ac870 &entry = D_17ac870[treasure ? treasure->unknown20.index : 0];
        FUN_013aacc0(state, entry.string0, entry.length14);
        results = 1;
    }
    return results;
}
