/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_index.h"

/* Lua's lua_settable as the game calls it (tlg_hks_index.h): the table at
 * the index given the top value under the key below it, both popped. No
 * copy is kept in the executable. derived name */
void lua_settable(lua_State *s, int index)
{
    HksObject *table = indexToHksObjectFastUnchecked(s, index);
    HksObject *top = s->top;
    FUN_00db84e0(s, table, top - 2, top - 1);
    s->top -= 2;
}
