/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <setjmp.h>

#include "tlg_hks.h"
#include "tlg_hks_memory.h"

/* derived names: a thread's state as its context's swap reads it
 * (tlg_hks.h's lua_State has the same fields flat): its calls (the records,
 * their room's end, the running one, the instructions and the depth at
 * +0x40, copied without their padding when assigned), its stack's top,
 * base, end and first value, its open upvalues and its name */
struct HksCallStack00dc6590 { /* derived name */

    HksCallStack00dc6590()
        : callInfos(0), callInfoLimit(0), callInfo(0), pc(0), unknown38(0), unknown40(0)
    {
    }

    HksCallInfo *callInfos;
    HksCallInfo *callInfoLimit;
    HksCallInfo *callInfo;
    const u32 *pc;
    const u32 *unknown38;
    int unknown40;
};

struct HksDataStack00dc6590 { /* derived name */
    HksObject *top;
    HksObject *base;
    HksObject *last;
    HksObject *stack;
};

struct HksThread00dc6590 { /* derived name */
    u8 unknown0[0x18];
    HksCallStack00dc6590 calls; /* +0x18 */
    HksDataStack00dc6590 data;  /* +0x48 */
    HksUpvalue *openUpvalues;   /* +0x68 */
    u8 unknown70[0x38];
    HksString *name; /* +0xa8 */
};

/* derived names: an object of the collector's list at +0xd0, linked at
 * +0xb8 */
struct HksListed00dc6590 { /* derived name */
    u8 unknown0[0xb8];
    HksListed00dc6590 *next; /* +0xb8 */
};

/* derived names: the collector (the global state from +0x58, tlg_hks.h's
 * HksCollector): the error's jump at +0x40, the thread it calls on
 * (+0x48) and the one it runs the finalizers on (+0x50), made when first
 * needed, set while every userdata is finalized (+0xb8), a list's head,
 * tail and pending part at +0xd0 to +0xe0, and the next userdata to
 * finalize at +0x148 */
struct GarbageCollector00dc6590 { /* derived name */
    u8 unknown0[0x40];
    jmp_buf *errorJump;   /* +0x40 */
    lua_State *state;     /* +0x48 */
    lua_State *finalizer; /* +0x50 */
    u8 unknown58[0x60];
    int finalizing; /* +0xb8 */
    u8 unknownbc[0x14];
    HksListed00dc6590 *head;    /* +0xd0 */
    HksListed00dc6590 *tail;    /* +0xd8 */
    HksListed00dc6590 *pending; /* +0xe0 */
    u8 unknowne8[0x60];
    HksUserdata *pendingUserdata; /* +0x148 */
};

class GarbageCollector
{
  public:
    static int luaWrapper_finalizeUserdata(lua_State *s);
};

/* derived names: Lua's lua_newthread (its body not written), the new
 * thread's name, Lua's lua_pcall and the closure of a C function with a
 * name pushed (their bodies not written) */
lua_State *FUN_00dc6a30(lua_State *s);
extern HksString D_598c060;
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);
void FUN_00dd6ba0(lua_State *s, int (*function)(lua_State *state), int upvalueCount,
                  const char *name, int unknown4, int unknown5);

/* hksi_hks_pushnamedcclosure (the name from its assertion message,
 * vm-core.cpp line 1118), inlined: a named C function's closure with no
 * upvalue pushed */
static inline void hksi_hks_pushnamedcclosure(lua_State *s, int (*function)(lua_State *state),
                                              const char *name)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x1aa1ab76, "s != NULL", "hksi_hks_pushnamedcclosure",
               "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1118);
        __builtin_trap();
    }
    FUN_00dd6ba0(s, function, 0, name, 0, 0);
}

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
void FUN_00dc6590(GarbageCollector00dc6590 *collector, lua_State *s)
{
    collector->finalizing = 1;
    if (!collector->finalizer) {
        collector->finalizer = FUN_00dc6a30(collector->state);
        reinterpret_cast<HksThread00dc6590 *>(collector->finalizer)->name = &D_598c060;
        hksi_hks_pushnamedcclosure(collector->finalizer,
                                   &GarbageCollector::luaWrapper_finalizeUserdata,
                                   "&GarbageCollector::luaWrapper_finalizeUserdata");
        hksi_lua_pop(collector->state, 1);
    }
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
    collector->finalizing = 0;
    if (!done) {
        if (HksListed00dc6590 *pending = collector->pending) {
            if (pending != collector->tail) {
                HksListed00dc6590 *head = collector->head;
                collector->head = pending->next;
                pending->next = 0;
                collector->tail->next = head;
                collector->tail = collector->pending;
            }
            collector->pending = 0;
        }
        longjmp(*collector->errorJump, 1);
    }
}
