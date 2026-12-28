/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* Lua's lua_pushinteger: the integer pushed as a number (tag 3). No address
 * of its own: the link inlines it, as lua_pushboolean (hks_lua_pushboolean.cpp),
 * at 0x7d8d64 in FUN_007d8ca0 and in the loop of FUN_001b0d10, where the
 * stack's top is loaded ahead of the loop behind the list's block (0x7d8d4f,
 * 0x7d8d53; 0x1b0e08, 0x1b0e0c). In FUN_002b0d10 the answer of a search is
 * converted as an int (0x2b0e5b), where the push in the unit folds it */
void lua_pushinteger(lua_State *L, int n)
{
    HksObject *top = L->top;
    top->value.number = n;
    top->type = 3;
    L->top = top + 1;
}
