/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

typedef int (*lua_CFunction)(lua_State *state);

/* derived names: the VM's push of a named C function with upvalues popped
 * into it (leaf_00de9a80.cpp's declaration) and the iterator gmatch returns
 * ("gmatch_iterator", its body not written) */
void FUN_00dd6ba0(lua_State *state, lua_CFunction function, int upvalues, const char *name,
                  int unknown4, int unknown5);
int FUN_00de2870(lua_State *state); /* derived name */

/* derived name: the string library's "gmatch" and "gfind" (Lua's gmatch;
 * their entries in the table at 0x16bcfa0): the second argument compiled as
 * a pattern, then an iterator over the first argument's matches holding the
 * pattern, the position 0, the string and, when the pattern has captures,
 * a userdata with room for them as its upvalues */
int FUN_00de2460(lua_State *s)
{
    setTop(s, 2);
    hksi_luaL_checklstring(s, 1, 0);
    size_t l = 0;
    const char *p = hksi_luaL_checklstring(s, 2, &l);
    HksPattern *pattern = FUN_00dc1c70(s, p, l, 0, 0);
    pushInteger(s, 0);
    hksi_lua_pushvalue(s, 1);
    if (pattern->captureCount)
        FUN_00dba890(s, pattern->captureCount * sizeof(void *));
    FUN_00dd6ba0(s, FUN_00de2870, pattern->captureCount ? 4 : 3, "gmatch_iterator", 1, 0);
    return 1;
}
