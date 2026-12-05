/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's luaB_getfenv, the "getfenv" entry of the base
 * library's table at 0x16bc7e0: the environment of the first argument
 * pushed; a number names the function that many levels up the stack (0 the
 * running thread), no argument the caller; any other value than a script
 * function reads the running thread's; after an error raised, one result
 * all the same */
int FUN_00def9b0(lua_State *state) /* derived name */
{
    if (argumentCount(state) > 0) {
        if (isNumber(state, 1)) {
            const int level = toNumber(state, 1);
            setTop(state, 0);
            if (level == 0) {
                pushThread(state);
            } else {
                if (level < 0)
                    FUN_00dd3450(state, 1, "level must be non-negative");
                lua_Debug ar;
                if (!hksi_lua_getstack(state, level, &ar)) {
                    FUN_00dbe320(state, "invalid level %d", level);
                    return 1;
                }
                FUN_00d908f0(state, "f", &ar);
                if (typeAt(state, -1) == 0) {
                    FUN_00dbe320(state, "no function environment for tail call at level %d", level);
                    return 1;
                }
            }
        } else if (typeAt(state, 1) != 9) {
            setTop(state, 0);
            pushThread(state);
        }
    } else {
        lua_Debug ar;
        if (!hksi_lua_getstack(state, 1, &ar)) {
            FUN_00dbe320(state, "Invalid level");
            return 1;
        }
        FUN_00d908f0(state, "f", &ar);
    }
    hksi_lua_getfenv(state, 1);
    return 1;
}
