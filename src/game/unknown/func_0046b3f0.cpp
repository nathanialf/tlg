/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a script C function: FUN_00470da0 at argument 1 (the fire
 * manager's object pushed, and set from the argument when there is one),
 * one result. */
struct lua_State;
void FUN_00470da0(lua_State *state, int argument); /* derived name */

int FUN_0046b3f0(lua_State *state) /* derived name */
{
    FUN_00470da0(state, 1);
    return 1;
}
