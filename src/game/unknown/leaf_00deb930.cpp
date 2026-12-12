/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the debug library's "setmetatable" (its entry in the table
 * at 0x16bc940): the first argument's metatable set to the second, nil, a
 * table or a struct; pushes true */
int FUN_00deb930(lua_State *state)
{
    luaL_checkany(state, 1);
    const HksObject *metatable = state->base + 1;
    const int type = metatable < state->top ? metatable->type & 0xf : -1;
    if (!(type == 0 || type == 5 || type == 12))
        FUN_00dd3450(state, 2, "nil, table or struct expected");
    setTop(state, 2);
    hksi_lua_setmetatable(state, 1);
    pushBoolean(state, true);
    return 1;
}
