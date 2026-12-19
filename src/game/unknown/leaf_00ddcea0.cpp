/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* The base library's hpairs by its body (derived name; registered by
 * FUN_00dbe830 with the helper the VM loop runs inline): for a table or
 * structure argument, the iterator in the running function's first upvalue,
 * the argument and a nil whose value word is cleared after the push (the
 * base stores the top between the tag and the word, 0xddcf2e); three
 * results. */
int FUN_00ddcea0(lua_State *s) /* derived name */
{
    hksL_checktable(s, 1);
    hksi_lua_pushvalue(s, LUA_GLOBALSINDEX - 1);
    hksi_lua_pushvalue(s, 1);
    pushNil(s);
    s->top[-1].value.pointer = 0;
    return 3;
}
