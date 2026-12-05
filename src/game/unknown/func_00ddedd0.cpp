/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: luaL_checkinteger by its arguments (FUN_00dbf960, its body
 * not written) */
int FUN_00dbf960(lua_State *s, int argument);

/* derived name: the table library's "insert" (Lua's tinsert, its entry in
 * the table at 0x16bd100): the last argument stored at the position the
 * second one gives (the end without it), the elements from there up moved
 * one place */
// NONMATCHING: 89/116, the loop's loads: the base reads the top once in the loop's guard (both arms, not
// forwarded from setTop's store) and the frame's base at the loop's head each pass; here GVN PRE splits both.
int FUN_00ddedd0(lua_State *s)
{
    const int count = argumentCount(s);
    hksi_hksL_checktable(s, 1);
    const int n = hksi_lua_objlen(s, 1);
    int pos;
    if (count == 2) {
        pos = n + 1;
    } else if (count >= 3) {
        pos = FUN_00dbf960(s, 2);
        setTop(s, 3);
    } else {
        FUN_00dbe320(s, "inserted value must be specified");
        return 0;
    }
    for (int i = n; i >= pos; --i) {
        hksi_lua_rawgeti(s, 1, i);
        hksi_lua_rawseti(s, 1, i + 1);
    }
    hksi_lua_rawseti(s, 1, pos);
    return 0;
}
