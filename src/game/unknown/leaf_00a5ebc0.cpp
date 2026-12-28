/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b6b30.h"

/* derived names: a script C function that ends the spells (the pointer at
 * 0x5827ee0) and returns 0 (no results). FUN_00a5d530
 * registers it (lea at 0xa5e119) through FUN_00c87e30 under the script name
 * "Spell_End" (its description "Spell_End()"); the VM's strings name
 * lua_State. The C function's own name is unknown. */
struct lua_State;

extern Object016b6b30 *D_5827ee0; /* derived name: the spells (leaf_00a5e250.cpp) */

int FUN_00a5ebc0(lua_State *state) /* derived name */
{
    D_5827ee0->end();
    return 0;
}
