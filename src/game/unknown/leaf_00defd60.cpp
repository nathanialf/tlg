/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_lua_bindings.h"

/* The script base library's "newproxy" (Lua's luaB_newproxy; its entry in
 * the table at 0x16bc680, derived name): a new one-byte userdata; given a
 * userdata, the new one shares its metatable; given true, it gets a new
 * table as its metatable; the argument removed; one result. */
// NONMATCHING: the type tests are a switch here (1, then 7 and 2), the base tests 7 and 2 first and 1
// after; the closing hksi_lua_remove(1) keeps -1 in r15 across the calls and both frame tests (the
// abs form (n - 1) ^ -1), here folded to one `neg`
int FUN_00defd60(lua_State *s) /* derived name */
{
    if (argumentCount(s) <= 0) {
        FUN_00dba890(s, 1);
        return 1;
    }
    setTop(s, 1);
    FUN_00dba890(s, 1);
    if (isUserdata(s, 1)) {
        if (getMetatable(s, 1))
            hksi_lua_setmetatable(s, 2);
    } else if (s->base < s->top && (s->base->type & 0xf) == 1 && toBoolean(s, 1)) {
        FUN_00d91880(s, 5, 5);
        hksi_lua_setmetatable(s, 2);
    }
    hksi_lua_remove(s, 1);
    return 1;
}
