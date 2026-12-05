/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_hks.h"

/* derived names: the script C function "MSSetTRS_Entity" (the name FUN_001db8b0
 * registers, lea at 0x1ddfb6): the names of the first two arguments handed to
 * FUN_008d9380 by their indices with 1, and whether it answered non-zero
 * pushed as a boolean. Returns 1. The pair: FUN_008d6330 (0) and
 * FUN_008d6460 (1). */
int FUN_008d9380(unsigned child, unsigned parent, int mode); /* derived name */

int FUN_008d6460(lua_State *state) /* derived name */
{
    Name child = nameArgument(state, 1);
    Name parent = nameArgument(state, 2);
    pushBoolean(state, FUN_008d9380(child.index, parent.index, 1) != 0);
    return 1;
}
