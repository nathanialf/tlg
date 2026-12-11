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
inline int setEnvironment(lua_State *state, int index)
{
    HksObject *object;
    if (indexToHksObjectUnchecked(state, index, &object)) {
        --state->top;
        return 0;
    }
    const int result = FUN_00db7c80(state, object, state->top - 1);
    --state->top;
    return result != 0;
}

// NONMATCHING: 141 bytes for 137, every block, store and test the base's (round 1703E, 3 compiles: the
// helper with an exit in each arm and its result `!= 0` returned by this function gives the base's
// `add qword [rbx+0x48], -0x10; test eax, eax; setne al; movzx eax, al` and the short arm's own store).
// Left: the zero. The base makes it in one block the count's test jumps to and the short arm falls
// into (`xor eax, eax; jmp` at 0xdeb4f9); here the three results are one phi, MachineCSE joins the two
// zeros into the entry's (both feed that phi), and it lives in r14 across the calls (`xor r14d, r14d`
// at the entry, `movzx r14d, al`, `mov eax, r14d`). The base's two zeros are not one phi's inputs: the
// form that keeps the helper's join apart from the return is not found (an out-parameter local through
// indexToHksObjectUnchecked: the same bytes). Before round 1703E: 31/46 with the tail as `mov eax, 1`
// and a branch (the helper's result tested) and the top's store sunk to the join.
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
        return setEnvironment(state, -2);
    }
    return 0;
}
