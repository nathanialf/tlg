/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scripteval00a2efa0.h"

/* derived names: the script function a dotted name gives ("Ai2.CallPrepareTick")
 * called under the script functions' lock with `count` arguments, its int
 * result through `result` (FUN_00a2f370 gives the lock back); a name that
 * does not lead to a function leaves the stack as it was and gives 0 */
// NONMATCHING: 604 bytes for 615 single-unit (rounds 1342C to 1357C; 5 compiles; 1357C: the nil test as
// its own early `giveBack(top); return 0;` ahead of the switch gave two tails, 688 bytes): equal to the
// getfield's call (0xa2f0f2); the switch on the kind gives the base's one failure tail (0xa2f183, the
// return's 0 set at its top). Left: (1) the base tests the kind for 0 before 5 (`test eax, eax; je`), here
// the nil case is folded into the default (same block) and only 5 is tested; (2) the 9/10 to 6 mapping is
// a cmov here where the base branches straight to the lookup (0xa2f127) and tests the tag against 9
// before the dot, the -1 of an unknown tag threaded to the failure. Next: what keeps the nil case its own
// edge until the switch is lowered (a case 0 whose body differs from the default's in the IR)
int FUN_00a2efa0(const char *name, int count, const ScriptArgument00a2efa0 *arguments, int *result)
{
    D_5938c40->functions->mutex.lock();
    lua_State *state = D_5938c40->functions->state();
    const int top = argumentCount(state);
    char path[0x400];
    path[sizeof path - 1] = 0;
    strncpy(path, name, sizeof path - 1);
    char *part = path;
    int type;
    for (;;) {
        char *dot = strchr(part, '.');
        if (dot)
            *dot = 0;
        if (part == path)
            getField(state, state->globalTable, part);
        else
            getField(state, state->top[-1], part);
        type = hksi_lua_type(state, -1);
        if (!dot || type != 5)
            break;
        part = dot + 1;
    }
    switch (luaType(type)) {
    case 0: /* nothing under the name */
        break;
    case 5: /* a function */
        return FUN_00a2f370(count, arguments, result, 0, top);
    default: /* something that is not a function */
        break;
    }
    giveBack(top);
    return 0;
}
