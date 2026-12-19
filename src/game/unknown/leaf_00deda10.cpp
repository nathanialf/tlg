/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the step of a table's traversal after the key on the stack
 * (FUN_00dbc000, leaf_00dbc000.cpp) */
int FUN_00dbc000(lua_State *state); /* derived name */

/* The script base library's "next" (its table at 0x16bc670, name and
 * function in turn): the key and the value after the key it is given in its
 * table argument; two results. */
int FUN_00deda10(lua_State *state) /* derived name */
{
    hksL_checktable(state, 1);
    FUN_00dbc000(state);
    return 2;
}
