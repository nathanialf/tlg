/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"

/* derived names: a script C function that passes the guide (the pointer at
 * 0x581e3a8) and its state to FUN_00b15480 (leaf_00b15480.cpp) and returns
 * 0 (no results); the callee reads the arguments from the state.
 * FUN_00874ec0 registers it (lea at 0x875051) through FUN_00c87e30 under the
 * script name "Guide_SetGuideNum" (its description "Guide_SetGuideNum(size)");
 * the VM's strings name lua_State. The C function's own name is unknown. */
int FUN_00875980(lua_State *state) /* derived name */
{
    FUN_00b15480(D_581e3a8, state);
    return 0;
}
