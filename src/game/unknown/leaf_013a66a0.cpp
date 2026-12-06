/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_game_object05945a38.h"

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
