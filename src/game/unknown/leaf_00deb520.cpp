/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: an argument's integer (FUN_00dbf960, its body not
 * written; leaf_00dbf3f0.cpp's) */
int FUN_00dbf960(lua_State *s, int argument);

/* derived name: Lua's lua_setlocal: a call's local n set from the value on
 * the stack's top, which is popped; its name, null without one
 * (leaf_00db5b50.cpp) */
const char *FUN_00db5b50(lua_State *s, const lua_Debug *ar, int n);

/* derived name: Lua's getthread (as in leaf_00deae90.cpp) */
static inline lua_State *getThread(lua_State *state, int *argument)
{
    const bool thread = hksi_lua_type(state, 1) == 8;
    *argument = thread;
    return thread ? toThread(state, 1) : state;
}

/* derived name: Lua's db_setlocal, the debug library's "setlocal" (its
 * entry in the table at 0x16bc920): local n of the call at a level of a
 * thread set to the value after them, its name returned; nothing for a
 * negative level or a local it does not have (the value then popped) */
// NONMATCHING: getthread: the base branches on `type == 8` then on `type - 9 < 2` (hksi_lua_type's
// mapping) with the argument a phi of 0 and 1 (`xor eax, eax`, `mov al, 1`, `movzx r15d, al`); here
// the function test comes first and the argument is `sete`; hksi_lua_xmove's `from != NULL` assertion
// (0xc00f238a, line 1455) is the base's and not written (added to the header it outlines xmove from
// FUN_00decbe0, whose base has no such check, and breaks FUN_00ded030's row); then the thread's null test scheduled after the record's stores (size equal)
int FUN_00deb520(lua_State *state) /* derived name */
{
    int argument;
    lua_State *thread = getThread(state, &argument);
    const int level = FUN_00dbf960(state, argument + 1);
    const int n = FUN_00dbf960(state, argument + 2);
    luaL_checkany(state, argument + 3);
    if (level < 0)
        return 0;
    lua_Debug ar;
    if (!hksi_lua_getstack(thread, level, &ar))
        FUN_00dd3450(state, argument + 1, "(level out of range)");
    hksi_lua_xmove(state, thread, 1);
    const char *name = FUN_00db5b50(thread, &ar, n);
    if (!name) {
        thread->top -= 1;
        return 0;
    }
    pushString(state, name);
    return 1;
}
