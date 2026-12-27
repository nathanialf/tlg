/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"
#include "tlg_types.h"

/* derived names: a script C function that passes the object the pointer at
 * 0x581e3a8 holds and its state to FUN_00b16bd0 and returns 0 (no results);
 * the callee reads the arguments from the state. FUN_00874ec0 registers it
 * (lea at 0x874fc0) through FUN_00c87e30 under the script name
 * "Guide_SetIgnoreFade" (its description
 * "Guide_SetIgnoreFade(keycode,isIgnore)"); the VM's strings name lua_State.
 * The C function's own name is unknown. */
struct lua_State;

int FUN_00875780(lua_State *state) /* derived name */
{
    D_581e3a8->setIgnoreFade(state);
    return 0;
}
