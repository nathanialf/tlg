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

/* hksi_luaL_addvalue (vm-aux.cpp): the value at the top added to a buffer */
void FUN_00dd30b0(luaL_Buffer *buffer);

/* derived names: luaL_optlstring and luaL_optinteger by their arguments
 * (leaf_00dd50c0.cpp, leaf_00dc0440.cpp) */
const char *FUN_00dd50c0(lua_State *state, int argument, const char *def, size_t *length);
int FUN_00dc0440(lua_State *s, int argument, int def);

/* derived name: the table library's "concat" (Lua's tconcat): the values
 * of the table argument from the third argument (1) to the fourth (the
 * table's length) joined by the second (an empty separator) */
int FUN_00ddeaf0(lua_State *s)
{
    hksL_checktable(s, 1);
    size_t lsep = 0;
    const char *sep = FUN_00dd50c0(s, 2, "", &lsep);
    int i = FUN_00dc0440(s, 3, 1);
    const int last = FUN_00dc0440(s, 4, hksi_lua_objlen(s, 1));
    luaL_Buffer b;
    hksi_luaL_buffinit(s, &b);
    if (i <= last) {
        for (;;) {
            hksi_lua_rawgeti(s, 1, i);
            FUN_00dd30b0(&b);
            if (i >= last)
                break;
            hksi_luaL_addlstring(&b, sep, lsep);
            ++i;
        }
    }
    luaL_pushresult(&b);
    return 1;
}
