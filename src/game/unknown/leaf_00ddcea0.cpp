/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* The base library's hpairs by its body (derived name; registered by
 * FUN_00dbe830 with the helper the VM loop runs inline): for a table or
 * structure argument, the iterator in the running function's first upvalue,
 * the argument and a nil whose value word is cleared too; three results. */
// NONMATCHING: hksi_hksL_checktable's type test, the class of FUN_00deda10 (the base branches twice
// on (not 9 or 10) and 5, then (not 9 or 10) and 12); written so FUN_00dbe830's address of it is defined
int FUN_00ddcea0(lua_State *s) /* derived name */
{
    hksi_hksL_checktable(s, 1);
    hksi_lua_pushvalue(s, LUA_GLOBALSINDEX - 1);
    hksi_lua_pushvalue(s, 1);
    HksObject *top = s->top;
    top->type = 0;
    top->value.pointer = 0;
    s->top = top + 1;
    return 3;
}
