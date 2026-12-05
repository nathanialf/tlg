/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* derived name: the base library's getmetatable (Lua's luaB_getmetatable):
 * the first argument's metatable's "__metatable" field when it has one,
 * else the metatable; nil without a metatable */
int FUN_00def430(lua_State *s)
{
    luaL_checkany(s, 1);
    if (!getMetatable(s, 1)) {
        pushNil(s);
        return 1;
    }
    const HksObject metatable = s->top[-1];
    pushString(s, "__metatable");
    const HksObject field = FUN_00db8210(s, metatable, s->top[-1]);
    HksObject *top = s->top - 1;
    *top = field;
    s->top = top + 1;
    if (typeAt(s, -1) == 0)
        pop(s, 1);
    return 1;
}
