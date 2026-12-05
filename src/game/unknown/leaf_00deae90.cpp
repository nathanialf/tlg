/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: an argument's integer (FUN_00dbf960, its body not
 * written; leaf_00dbf3f0.cpp's) */
int FUN_00dbf960(lua_State *s, int argument);

/* derived name: Lua's lua_getlocal: the name of a call's local n, its
 * value pushed; null without one (leaf_00d96010.cpp) */
const char *FUN_00d96010(lua_State *s, const lua_Debug *ar, int n);

/* derived name: Lua's getthread: the thread argument 1 names (the
 * arguments after it shifted by one), else the running one */
static inline lua_State *getThread(lua_State *state, int *argument)
{
    const bool thread = hksi_lua_type(state, 1) == 8;
    *argument = thread;
    return thread ? toThread(state, 1) : state;
}

/* derived name: Lua's db_getlocal, the debug library's "getlocal" (its
 * entry in the table at 0x16bc8d0): the name and the value of local n of
 * the call at a level of a thread; nothing for a negative level, an
 * argument error for a level past the stack's bottom or none for a local
 * it does not have */
// NONMATCHING: getthread: the base branches on `type == 8` then on `type - 9 < 2` (hksi_lua_type's
// mapping) with the argument a phi of 0 and 1 (`xor eax, eax`, `mov al, 1`, `movzx r15d, al`); here
// the function test comes first and the argument is `sete`; then the level and n held in other registers (the thread spilled) and the size off by 39 bytes
int FUN_00deae90(lua_State *state) /* derived name */
{
    int argument;
    lua_State *thread = getThread(state, &argument);
    const int level = FUN_00dbf960(state, argument + 1);
    const int n = FUN_00dbf960(state, argument + 2);
    if (level < 0)
        return 0;
    lua_Debug ar;
    if (!hksi_lua_getstack(thread, level, &ar)) {
        FUN_00dd3450(state, argument + 1, "level out of range");
        return 0;
    }
    const char *name = FUN_00d96010(thread, &ar, n);
    if (!name)
        return 0;
    hksi_lua_xmove(thread, state, 1);
    pushString(state, name);
    hksi_lua_insert(state, -2);
    return 2;
}
