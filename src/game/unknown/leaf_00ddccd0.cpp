/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

typedef int (*lua_CFunction)(lua_State *state);

/* derived name: the VM's push of a named C function with upvalues popped
 * into it (the other parameters not traced; leaf_00ded030.cpp) */
void FUN_00dd6ba0(lua_State *state, lua_CFunction function, int upvalues, const char *name,
                  int unknown4, int unknown5);

/* derived name: Lua's auxopen (lbaselib): a global function under `name`
 * holding its helper `helper` (named `helperName`) as its upvalue (the
 * base library's pairs and ipairs: FUN_00dbe830) */
void FUN_00ddccd0(lua_State *s, lua_CFunction function, const char *name, lua_CFunction helper,
                  const char *helperName)
{
    pushString(s, name);
    FUN_00dd6ba0(s, helper, 0, helperName, 1, 0);
    FUN_00dd6ba0(s, function, 1, name, 1, 0);
    hksi_lua_settable(s, LUA_GLOBALSINDEX);
}
