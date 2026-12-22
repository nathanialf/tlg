/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: an argument's integer (FUN_00dbf960, its body not
 * written; leaf_00dbf3f0.cpp's) */
int FUN_00dbf960(lua_State *s, int argument);

/* derived name: Lua's lua_getlocal: the name of a call's local n, its
 * value pushed; null without one (leaf_00d96010.cpp) */
const char *FUN_00d96010(lua_State *s, const lua_Debug *ar, int n);

/* derived name: Lua's getthread: the thread argument 1 names, else the
 * running one; true when argument 1 is the thread, the arguments after it
 * then one further on */
static inline bool getThread(lua_State *state, lua_State **thread)
{
    if (hksi_lua_type(state, 1) == 8) {
        *thread = toThread(state, 1);
        return true;
    }
    *thread = state;
    return false;
}

/* derived name: Lua's db_getlocal, the debug library's "getlocal" (its
 * entry in the table at 0x16bc8d0): the name and the value of local n of
 * the call at a level of a thread; nothing for a negative level, an
 * argument error for a level past the stack's bottom or none for a local
 * it does not have */
// NONMATCHING: 892 bytes for 872, 10 of 198 (round 2180E, 3 compiles): the entry, the calls and every
// block are the base's. Left: past the argument error (0xdeafed) the base jumps to the exit with ebx as
// the loop left it, so the value returned there is undefined: `return` of FUN_00dd3450's result with that
// result undefined before the link's constant propagation (its definition here returns nothing; returning
// FUN_00d9cfb0's result through it leaves the value real in this function, 893 bytes). The zero then
// lives from the entry in ebx and the other registers follow
int FUN_00deae90(lua_State *state) /* derived name */
{
    lua_State *thread;
    const int argument = getThread(state, &thread);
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
