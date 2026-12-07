/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <setjmp.h>

#include "tlg_hks_gc.h"
#include "tlg_hks_memory.h"

/* derived name: Lua's lua_pcall (its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* derived name: two values exchanged through a copy */
template <typename T> static inline void exchange(T &a, T &b)
{
    T copy = a;
    a = b;
    b = copy;
}

/* derived name: two threads' calls, stacks, open upvalues and names
 * exchanged, so that one runs on the other's stack */
static inline void swapContext(lua_State *a, lua_State *b)
{
    HksThread00dc6590 *x = reinterpret_cast<HksThread00dc6590 *>(a);
    HksThread00dc6590 *y = reinterpret_cast<HksThread00dc6590 *>(b);
    exchange(x->calls, y->calls);
    exchange(x->data, y->data);
    exchange(x->openUpvalues, y->openUpvalues);
    exchange(x->name, y->name);
}

/* FUN_00dc6590: every userdata waiting for its finalizer finalized, on the
 * collector's own thread (made on first use, the finalizers' wrapper
 * pushed on it): the state given runs on that thread's stack, with the
 * debugger off, calling the wrapper until it returns without an error (a
 * userdata whose finalizer failed is freed and skipped); unless the
 * wrapper said the list is done the error's jump is taken, the collector's
 * pending list joined to the head first. derived name */
// NONMATCHING: 1226 bytes for 1178 (round 1370E, 3 compiles). The base's blocks are all here: the
// thread's making, the context swaps (the calls' part copied whole into the copy, 0x30 bytes, and
// assigned without its padding, 0x2c: a non-POD part, hence the constructor), the finalizers' loop,
// the result and the list's join before the jump. Left: the loop. The base has one pcall, the loop's
// header entered by a `jmp` after the first pushvalue and the debugger's save (the debugger and the
// next userdata on the stack); this build rotates it (the pcall copied into the entry, its setup
// interleaved with the pushvalue, so the two copies' tails are not merged again), keeps &s->top and
// &s->base as hoisted addresses on the stack, and holds the debugger and next in r12/r13. A do-while
// with the test at the bottom gives the same output (SimplifyCFG threads it first). Lead: the hoisted
// field addresses (the overlay's GEP at +0x48 shared with the loop's top loads) and the reference to
// luaWrapper_finalizeUserdata, a GOT load single-unit (`lea` in a mini with leaf_00dc6ea0.cpp).
void FUN_00dc6590(HksCollector *collector, lua_State *s)
{
    collector->finalizingAll = 1;
    makeFinalizerThread(collector);
    swapContext(s, collector->finalizer);
    hksi_lua_pushvalue(s, -1);
    HksDebugger *debugger = s->global->debugger;
    s->global->debugger = 0;
    while (FUN_00d95600(s, 0, 1, 0)) {
        HksUserdata *next = collector->pendingUserdata->next;
        setTop(s, 1);
        HksUserdata *failed = collector->pendingUserdata;
        freeBlock(collector->state, failed, failed->flags >> 10, 0x1b);
        collector->pendingUserdata = next;
        hksi_lua_pushvalue(s, -1);
    }
    const int done = static_cast<int>(toNumber(s, 2));
    setTop(s, 1);
    swapContext(s, collector->finalizer);
    s->global->debugger = debugger;
    collector->finalizingAll = 0;
    if (!done) {
        if (lua_State *split = collector->splitThread) {
            if (split != collector->lastThread) {
                lua_State *first = collector->firstThread;
                collector->firstThread = split->nextThread;
                split->nextThread = 0;
                collector->lastThread->nextThread = first;
                collector->lastThread = collector->splitThread;
            }
            collector->splitThread = 0;
        }
        longjmp(*collector->errorJump, 1);
    }
}
