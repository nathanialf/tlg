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
/* derived name: Lua's lua_setfenv: the environment of the value at an
 * index set to the stack's top, which is popped on either way (the base
 * stores the top in each arm: `mov [rbx+0x48], rdx` at 0xdeb4f5, `add qword
 * [rbx+0x48], -0x10` after the call at 0xdeb505); whether it took */
inline bool setEnvironment(lua_State *state, int index)
{
    HksObject *object;
    if (indexToHksObjectUnchecked(state, index, &object)) {
        --state->top;
        return false;
    }
    const int result = FUN_00db7c80(state, object, state->top - 1);
    --state->top;
    return result != 0;
}

// NONMATCHING: 141 bytes for 137: the answer kept in a bool from the start gives the base its registers and leaves the
// entry without a zero. Left: two blocks `xor eax, eax; jmp` side by side, one for the short arm and one for the
// count, where the base has one that both reach (0xdeb4f9)
int FUN_00deb490(lua_State *state)
{
    bool set = false;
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
        set = setEnvironment(state, -2);
    }
    return set;
}
