/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

extern const char D_15bea8d[99];  /* the assertion's format */
extern const char D_15b8c8e[10];  /* "s != NULL" */
extern const char D_15bc26e[18];  /* "luaL_checkinteger" */
extern const char D_15b8c98[44];  /* the state parameter's message */
extern const char D_15b8ee2[101]; /* vm-aux.cpp's name, as its assertions pass it */
extern const char D_15bc280[8];   /* "integer" */

/* luaL_checkinteger (the name from its assertion message; its home
 * vm-aux.cpp) as a function of its own, luaL_checknumber's twin
 * (leaf_00dbf4d0.cpp): the argument's number through any pseudo-index made
 * an int (Lua's lua_tointeger, 0 when the index reaches nothing); when it
 * is 0 and the argument holds no number, the argument error "integer
 * expected" */
int FUN_00dbf960(lua_State *s, int argument)
{
    if (!(s != 0)) {
        printf(D_15bea8d, 0x131003a2, D_15b8c8e, D_15bc26e, D_15b8c98, D_15b8ee2, 311);
        __builtin_trap();
    }
    HksObject *value;
    const int d =
        indexToHksObjectSafe(s, argument, &value) ? 0 : static_cast<int>(FUN_00db6f40(s, value));
    if (d == 0 && (indexToHksObjectSafe(s, argument, &value) || !FUN_00db70c0(s, value)))
        FUN_00dd38c0(s, argument, D_15bc280);
    return d;
}
