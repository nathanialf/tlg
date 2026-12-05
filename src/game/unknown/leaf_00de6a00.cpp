/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: luaL_error (FUN_00dbe320) */
int FUN_00dbe320(lua_State *state, const char *format, ...);

/* derived name: Lua's getfield of the os library's date table (loslib, by
 * its use): the table's (argument 1) field `key` as an integer, 0 when it
 * holds no number; the error when a field that is not optional holds none
 * (nothing is returned then: the error does not return) */
// NONMATCHING: the base keeps &s->top for the pop in a stack slot (`lea rax, [rbx+0x48]` in both arms
// of the key's push) and tests the value at the top with no select of null (`jb` alone); the build pops
// through the state and keeps `cmovae` in the first lua_isnumber
int FUN_00de6a00(lua_State *s, const char *key, int optional)
{
    hksi_lua_getfield(s, 1, key);
    int result;
    if (!optional && !isNumberAt(s, -1)) {
        FUN_00dbe320(s, "%s must be in the table", key);
    } else {
        result = isNumberAt(s, -1) ? (int)numberAt(s, -1) : 0;
        hksi_lua_pop(s, 1);
    }
    return result;
}
