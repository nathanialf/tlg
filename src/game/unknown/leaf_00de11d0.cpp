/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: luaL_checkinteger by its arguments (FUN_00dbf960, its body
 * not written) */
int FUN_00dbf960(lua_State *s, int argument);

/* derived name: the string library's rep (Lua's str_rep): the first
 * argument's characters repeated the second argument's number of times */
// NONMATCHING: FUN_00de1090's buffer end (the base adds 0x200 to the buffer's address in a register; here
// `lea r15, [rbp-0x30]`) and the base unswitches the loop on the string's null test (two loops)
int FUN_00de11d0(lua_State *s)
{
    size_t length = 0;
    const char *string = hksi_luaL_checklstring(s, 1, &length);
    const int n = FUN_00dbf960(s, 2);
    luaL_Buffer b;
    hksi_luaL_buffinit(s, &b);
    for (int i = 0; i < n; i++)
        hksi_luaL_addlstring(&b, string, length);
    luaL_pushresult(&b);
    return 1;
}
