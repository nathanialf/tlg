/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* luaL_checkoption (leaf_00dd3bc0.cpp) */
int FUN_00dd3bc0(lua_State *s, int argument, const char *def, const char *const *names);
int FUN_00dbe320(lua_State *state, const char *format, ...); /* derived name */

/* derived names: the compiler settings the function below takes as its
 * first argument and their values, null-ended lists for luaL_checkoption
 * (generated from the base by tools/gen_data_inc.py, docs/DECISIONS.md D18) */
static const char *D_57ac950[6] = {
#include "gen/D_57ac950.inc"
};
static const char *D_57ac980[3] = {
#include "gen/D_57ac980.inc"
};

/* derived name: havokscript.compilersettings(setting, "enable" or
 * "disable"): sets "emit_struct" or "global_memoization" of the state's
 * compiler settings; the three bytecode sharing settings are an error in
 * this build */
int FUN_00de9e70(lua_State *state) /* derived name */
{
    const int setting = FUN_00dd3bc0(state, 1, 0, D_57ac950);
    const int value = FUN_00dd3bc0(state, 2, 0, D_57ac980);
    if (setting == 2 || setting == 3 || setting == 4)
        FUN_00dbe320(state, "Attempt to change bytecode sharing settings but bytecode sharing is "
                            "not enabled in this build");
    else if (setting == 0)
        state->global->compilerSettings.emitStruct = value;
    else if (setting == 1)
        state->global->compilerSettings.globalMemoization = value;
    return 0;
}
