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

/* derived name: Lua's type of each of the VM's tags 0 to 8 (nil 0, boolean
 * 1, light userdata 6, number 2, string 3, table 4, function 5, userdata 7,
 * thread 8; leaf_0047cbc0.cpp) */
extern const int D_151e510[9];

/* derived name: Lua's lua_type of a VM type, -1 for none */
static inline int luaType(int type) /* derived name */
{
    return (unsigned)type <= 8 ? D_151e510[type] : -1;
}

/* derived name: the stack put back to `top` and the script functions'
 * lock given back */
static inline void giveBack(int top) /* derived name */
{
    Object05938c40 *game = D_5938c40;
    lua_State *current = game->functions->thread->state;
    pop(current, argumentCount(current) - top);
    game->functions->mutex.unlock();
}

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
