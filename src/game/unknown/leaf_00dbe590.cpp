/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* hksi_lua_call (FUN_00d95e60) */
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* derived name: Lua's luaB_print (the "print" entry of the base library's
 * table at 0x16bc680): each argument passed through the global "tostring"
 * and printed, a tab between them and a newline after; an argument error
 * when "tostring" gives no string */
int FUN_00dbe590(lua_State *s)
{
    const int n = argumentCount(s);
    for (int i = 1; i <= n; i++) {
        hksi_lua_getfield(s, LUA_GLOBALSINDEX, "tostring");
        pushValue(s, i);
        FUN_00d95e60(s, 1, 1);
        const char *text = toLString(s, -1, 0);
        if (!text) {
            FUN_00dd3450(s, i, "tostring did not return a string to print");
            return 0;
        }
        printf("%s", text);
        if (i < n)
            putchar('\t');
    }
    putchar('\n');
    return 0;
}
