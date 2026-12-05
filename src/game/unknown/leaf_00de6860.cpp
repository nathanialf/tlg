/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* luaL_checkoption (leaf_00dd3bc0.cpp) */
int FUN_00dd3bc0(lua_State *s, int argument, const char *def, const char *const *names);

/* derived names: Lua's os.setlocale tables: the category names, a null-ended
 * list for luaL_checkoption, and the C library's category of each
 * (generated from the base by tools/gen_data_inc.py, docs/DECISIONS.md D18) */
static const char *D_57ac8d0[7] = {
#include "gen/D_57ac8d0.inc"
};
static const int D_151f460[6] = {
#include "gen/D_151f460.inc"
};

/* derived name: Lua's os_setlocale, the os library's "setlocale" (its entry
 * in the table at 0x16bcd70): the locale of the category named by the
 * second argument ("all" by default) set to the first (a string, or nil to
 * ask), the result's name pushed (nil on failure) */
int FUN_00de6860(lua_State *state) /* derived name */
{
    const int category = FUN_00dd3bc0(state, 2, "all", D_57ac8d0);
    if (argumentCount(state) == 0)
        pushNil(state);
    luaL_checkany(state, 1);
    HksObject *value = state->base;
    const char *locale = 0;
    const bool isNil = value < state->top && (value->type & 0xf) == 0;
    if (!isNil) {
        if (value < state->top && ((value->type & 0xf) == 3 || (value->type & 0xf) == 4))
            locale = FUN_00db6b20(state, value, 0);
        else
            FUN_00dd38c0(state, 1, "string or nil");
    }
    setTop(state, 0);
    pushString(state, setlocale(D_151f460[category], locale));
    return 1;
}
