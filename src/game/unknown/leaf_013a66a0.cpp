/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_task00c3e720.h"

extern "C" unsigned long sceKernelReadTsc(void); /* the time stamp counter */

/* Lua's lua_gc by its arguments (leaf_00def340.cpp) */
int FUN_00dd5b60(lua_State *state, int what, int data);

/* derived names: the script machine whose lua_State is at +0x8 */
struct Machine013a66a0 { /* derived name */
    u8 unknown0[0x8];
    lua_State *state; /* +0x8 */
};

/* derived names: the script host at +0x40 of the object at 0x5938c40: its
 * recursive lock at +0x8 and its machine at +0x20 (none: a null state) */
struct Host013a66a0 { /* derived name */

    lua_State *state() const
    {
        return machine ? machine->state : 0;
    }

    u8 unknown0[0x8];
    RecursiveLock05945a38 lock; /* +0x8 */
    Machine013a66a0 *machine;   /* +0x20 */
};

struct Game013a66a0 { /* derived name: the object at 0x5938c40, seen from here */
    u8 unknown0[0x40];
    Host013a66a0 *host; /* +0x40 */
};

extern Game013a66a0 *D_5938c40;
extern int D_593aa74;   /* derived name: the kilobytes the collector last counted */
extern float D_5946d78; /* derived name: the divisor of the collection's time budget */

/* derived names: a timed garbage collection under the host's lock: the
 * kilobytes in use counted (LUA_GCCOUNT) and kept, the collector restarted,
 * steps of a sixteenth of the count each (LUA_GCSTEP) until a cycle ends or
 * the counter passes a budget made from the count, then the collector
 * stopped again */
void FUN_013a66a0() /* derived name */
{
    Host013a66a0 *host = D_5938c40->host;
    host->lock.lock();
    D_593aa74 = FUN_00dd5b60(host->state(), 3, 0);
    FUN_00dd5b60(host->state(), 1, 1);
    const unsigned long end = sceKernelReadTsc() + (unsigned long)(D_593aa74 * 5e-8f / D_5946d78);
    while (sceKernelReadTsc() < end) {
        if (FUN_00dd5b60(host->state(), 5, D_593aa74 / 16) == 1)
            break;
    }
    FUN_00dd5b60(host->state(), 0, 1);
    host->lock.unlock();
}

extern const char D_15b3814[10]; /* "OnRestart" */

/* derived names: Lua's lua_pcall (FUN_00d95600, its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* derived name: the truth of the stack's top value as lua_toboolean(s, -1)
 * reads it: false for an empty frame, nil or a false boolean */
static inline bool topToBoolean(lua_State *state)
{
    const HksObject *slot = state->top - 1;
    const HksObject *value = slot < state->base ? 0 : slot;
    const int type = slot >= state->base ? value->type & 0xf : 0;
    bool truth = false;
    if (type != 0) {
        truth = true;
        if (type == 1)
            truth = value->value.boolean != 0;
    }
    return truth;
}

/* derived name: the script's global "OnRestart" called with the two
 * numbers: its one result's truth when the call fails; a global that is not
 * a function popped; otherwise a full collection (LUA_GCCOLLECT) and 1. A
 * function of its own, handed the state: the host's null state is made and
 * kept in the base (`xor ebx, ebx; test rax, rax; je` at 0x13a6360), where a
 * state read and used in one body loses the null arm to its first use */
static int callOnRestart(lua_State *state, int first, int second)
{
    const HksObject globals = state->globalTable;
    FUN_013aacc0(state, D_15b3814, sizeof D_15b3814 - 1);
    const HksObject handler = FUN_00db8210(state, globals, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = handler;
    state->top = slot + 1;
    const HksObject *value = state->top - 1;
    if (value >= state->base && ((value->type & 0xf) == 9 || (value->type & 0xf) == 10)) {
        pushNumber(state, first);
        pushNumber(state, second);
        if (FUN_00d95600(state, 2, 1, 0) != 0)
            return topToBoolean(state);
    } else {
        pop(state, 1);
    }
    FUN_00dd5b60(state, 2, 1);
    return 1;
}

/* derived names: slot 6 of "ScriptMgrTask" (vtable 0x16d0fe8, its address at
 * 0x16d1028), the task's run: the script's "OnRestart" under the host's lock */
int Object016d0fe8::run(int argument, int resume)
{
    Host013a66a0 *host = D_5938c40->host;
    host->lock.lock();
    const int result = callOnRestart(host->state(), argument, resume);
    host->lock.unlock();
    return result;
}
