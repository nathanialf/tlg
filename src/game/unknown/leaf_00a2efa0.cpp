/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scripteval00a2efa0.h"

/* derived names: the script function a dotted name gives ("Ai2.CallPrepareTick")
 * called under the script functions' lock with `count` arguments, its int
 * result through `result` (FUN_00a2f370 gives the lock back); a name that
 * does not lead to a function leaves the stack as it was and gives 0 */
// NONMATCHING: 594 bytes for 615, equal to the getfield's call (0xa2f0f2) in a mini with leaf_00c91140.cpp
// (scriptKind inlined at the link; round 2156B, 2 compiles). Left: (1) the loop: the base tests the tag's
// range before the dot (`cmp eax, 9; jae` at 0xa2f129) and reads the table after the loop, so its loop asks
// the whole lua_type for a table (Lua's type of the stack's top out of line, `!= 4`), not the VM's type for 5;
// (2) the read kind is tested for nil, then for a function (0xa2f154): a switch at the link's end whose nil
// way has a block of its own that leaves no code (`case 0:` with the default's body is dropped and the one
// case left folds to the tag). Two ways out that each give the lock back make two tails (688 bytes): the
// unlock's decrement stops the tail merge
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
    switch (scriptKind(type)) {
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
