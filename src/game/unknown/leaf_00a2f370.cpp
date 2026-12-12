/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_scripteval00a2efa0.h"

extern const char D_15b37e6[]; /* "\nLUAERR: %s\n" */
extern const char D_15b37d4[]; /* "Lua unknown error" */

/* derived name: Lua's lua_pcall (FUN_00d95600, its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* derived names: pushes each argument by its type and calls the function
 * below them (with `extra` values pushed before the arguments, the caller's
 * own: FUN_00a2eaa0 passes 1, FUN_00a2efa0 0) for one result. A failed
 * call's message is logged twice (the second time read again from the
 * stack's top after the pop), and 0 returned; otherwise the result, when
 * asked for, is the number made an int or the boolean (0 for any other
 * type), and 1 returned. Either way the stack is put back to `top` and the
 * script functions' lock given back. */
// NONMATCHING: 731 bytes for 738 in a mini with leaf_00c831d0.cpp (round 1803E, 2 compiles): the
// pushes, the call, both logs and the stack given back are the base's in kind. Left: (1) the loop's
// blocks: the base lays the int, float and boolean pushes (0xa2f3c5..0xa2f412) above the switch's jump
// (entered by `jmp 0xa2f420`) and the boolean's push ends in the shared `add rax, 0x10` tail with the int's
// and nil's (its top in rax, the boolean in ecx); here they follow the nil push and the boolean keeps its
// own tail (top in rcx, the boolean in eax) falling into the latch; (2) the result's switch: the base
// tests nil first (`test edx, edx; je` to the shared zero store, 0xa2f5a1), then 2, then 1; here 2, 1,
// then a dead `test` for nil (its two edges one block). `case 0:` written with the default's store gives
// 1 then 2 and no nil test (SimplifyCFG drops a case whose block is the default's). Lead: the case
// weights of the lowered switch (nil first means its edge counted twice: its block and the default's
// one block when the switch is lowered but not when SimplifyCFG last ran).
int FUN_00a2f370(int count, const ScriptArgument00a2efa0 *arguments, int *result, int extra,
                 int top)
{
    lua_State *state = D_5938c40->functions->state();
    for (int i = 0; i < count; ++i) {
        const ScriptArgument00a2efa0 &argument = arguments[i];
        switch (argument.type) {
        case 1:
            FUN_00c89360(state, argument.value.object);
            break;
        case 2:
            pushString(state, argument.value.string);
            break;
        case 3:
            pushInteger(state, argument.value.integer);
            break;
        case 4:
            pushNumber(state, argument.value.number);
            break;
        case 5:
            pushBoolean(state, argument.value.boolean != 0);
            break;
        default:
            pushNil(state);
            break;
        }
    }
    if (FUN_00d95600(state, count + extra, 1, 0)) {
        HksObject *message = state->top - 1;
        const char *error = message < state->base ? 0 : FUN_00db6b20(state, message, 0);
        pop(state, 1);
        FUN_00c831d0(state, D_15b37e6, error ? error : D_15b37d4);
        const char *text = toLString(state, -1, 0);
        FUN_00c831d0(state, "LUAERR: %s\n\tat eval\n", text ? text : "unknown error");
        giveBack(top);
        return 0;
    }
    if (result) {
        switch (luaType(typeAtUnchecked(state, -1))) {
        case 0: /* nil */
            *result = 0;
            break;
        case 2: /* a number */
            *result = (int)numberAtUnchecked(state, -1);
            break;
        case 1: /* a boolean */
            *result = booleanAtUnchecked(state, -1);
            break;
        default:
            *result = 0;
            break;
        }
    }
    giveBack(top);
    return 1;
}
