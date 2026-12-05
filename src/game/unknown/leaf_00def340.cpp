/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* luaL_checkoption (leaf_00dd3bc0.cpp) and luaL_optinteger (leaf_00dc0440.cpp) */
int FUN_00dd3bc0(lua_State *s, int argument, const char *def, const char *const *names);
int FUN_00dc0440(lua_State *s, int argument, int def);

/* derived name: Lua's lua_gc by its arguments (FUN_00dd5b60, its body not
 * written): the collector's operation `what` with its datum */
int FUN_00dd5b60(lua_State *state, int what, int data);

/* derived names: Lua's collectgarbage tables: the option names, a
 * null-ended list for luaL_checkoption, and the collector's operation of
 * each (generated from the base by tools/gen_data_inc.py, docs/DECISIONS.md
 * D18) */
static const char *D_16bd370[8] = {
#include "gen/D_16bd370.inc"
};
static const int D_151f490[7] = {
#include "gen/D_151f490.inc"
};

/* derived name: Lua's luaB_collectgarbage, the base library's
 * "collectgarbage" (its entry in the table at 0x16bc7a0): the operation the
 * first argument names ("collect" by default) with the second (-1 by
 * default); "count" pushes the kilobytes in use with the bytes as their
 * fraction, "step" whether a cycle ended, the others their result */
int FUN_00def340(lua_State *state) /* derived name */
{
    const int option = FUN_00dd3bc0(state, 1, "collect", D_16bd370);
    const int data = FUN_00dc0440(state, 2, -1);
    const int what = D_151f490[option];
    const int result = FUN_00dd5b60(state, what, data);
    switch (what) {
    case 3:
        pushNumber(state, result + (float)FUN_00dd5b60(state, 4, 0) / 1024);
        return 1;
    case 5:
        pushBoolean(state, result != 0);
        return 1;
    default:
        pushInteger(state, result);
        return 1;
    }
}
