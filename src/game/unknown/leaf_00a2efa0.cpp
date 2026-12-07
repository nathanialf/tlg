/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_mutex.h"
#include "tlg_game_object01388080.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* the script VM's thread the game's functions run on and the script
 * functions' registry (+0x40 of the game), as leaf_00c89a10.cpp has them */
struct ScriptThread00ad4580 { /* derived name */
    u8 unknown0[0x8];
    lua_State *state; /* +0x8 */
};

struct ScriptFunctions05938c40 { /* derived name */
    u8 unknown0[0x8];
    Mutex013847e0 mutex;          /* +0x8 */
    ScriptThread00ad4580 *thread; /* +0x20 */

    lua_State *state() const /* derived name */
    {
        return thread ? thread->state : 0;
    }
};

/* derived name: a script call's argument (leaf_00b10e30.cpp,
 * leaf_00a8e280.cpp); only passed on here */
struct ScriptArgument00a2efa0;

/* derived names: the function on the stack's top called with the
 * arguments, its int result through `result`; the lock taken by the caller
 * given back and the stack put back to `top` (its body is not written) */
int FUN_00a2f370(int count, const ScriptArgument00a2efa0 *arguments, int *result, int unknown,
                 int top);

/* derived name: the value of a table under a string key pushed in the
 * key's place, the table read before the key is pushed */
static inline void getField(lua_State *state, HksObject table, const char *key) /* derived name */
{
    pushString(state, key);
    const HksObject field = FUN_00db8210(state, table, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = field;
    state->top = slot + 1;
}

/* derived name: the kind of a script value as the game counts them (0
 * none, 5 a function) */
static inline int scriptKind(int type) /* derived name */
{
    switch (type) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 6;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 5;
    case 7:
        return 7;
    case 8:
        return 8;
    default:
        return 0;
    }
}

/* derived names: the script function a dotted name gives ("Ai2.CallPrepareTick")
 * called under the script functions' lock with `count` arguments, its int
 * result through `result` (FUN_00a2f370 gives the lock back); a name that
 * does not lead to a function leaves the stack as it was and gives 0 */
// NONMATCHING: 596 bytes for 615 single-unit (round 1342C, 1 compile): equal to the getfield's call
// (0xa2f0f2); left: (1) the base keeps the kind as a lookup of the table at 0x151e510 (hks type to the
// game's kind: 0, 1, 6, 2, 3, 4, 5, 7, 8) tested for 0 and then for 5 (0xa2f148 to 0xa2f15b), where
// `kind == 5` folds to the type test and a cmov here: the zero test is its own branch in the
// source; (2) on failure the base reads D_5938c40 once for the state and the unlock (rax kept across the
// top's store, [rax+0x40] read again), here twice. Next: the source of the zero test (a branch of its own
// that the base's tail merging joins to the failure), then the failure path's one read of the game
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
    const int kind = scriptKind(type);
    if (kind == 5)
        return FUN_00a2f370(count, arguments, result, 0, top);
    lua_State *current = D_5938c40->functions->thread->state;
    pop(current, argumentCount(current) - top);
    D_5938c40->functions->mutex.unlock();
    return 0;
}
