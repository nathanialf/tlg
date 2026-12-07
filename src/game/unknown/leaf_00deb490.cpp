/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hks_obj_setfenv (leaf_00db7c80.cpp): the object's environment set to
 * the table, whether it took one (the table the stack's top here, `add
 * rdx, -0x10` at 0xdeb4ec) */
int FUN_00db7c80(lua_State *s, const HksObject *object, const HksObject *env);

/* derived name: the debug library's "setfenv" (its entry in the table at
 * 0x16bc910): with two arguments or more, the environment of the value
 * under the top set to the table on the top, which is popped; one result
 * when it took, none otherwise */
/* derived name: Lua's lua_setfenv(state, -2): the environment of the value
 * under the stack's top set to the top, which is popped; whether it took */
inline int setEnvironmentBelow(lua_State *state)
{
    const HksObject *object = state->top - 2;
    int result = 0;
    if (object >= state->base)
        result = FUN_00db7c80(state, object, state->top - 1);
    --state->top;
    return result;
}

// NONMATCHING: the tail only (31/46): the base gives the call's result as `test; setne; movzx` with the
// other paths' `xor eax, eax`, the build `mov eax, 1` and a branch to the shared zero (round 1238D:
// with FUN_00db7c80's three arguments the top's registers are the base's; `return ... != 0` in place
// of the test reshapes the whole function, 9/47)
int FUN_00deb490(lua_State *state)
{
    if (argumentCount(state) >= 2) {
        const HksObject *table = state->top - 1;
        int type = -1;
        if (table >= state->base) {
            type = table->type & 0xf;
            if (type == 9 || type == 10)
                type = 6;
        }
        if (type != 5)
            FUN_00dd38c0(state, -1, "table");
        if (setEnvironmentBelow(state))
            return 1;
    }
    return 0;
}
