/* src/include/tlg_hks_gc.h: the script VM's collector as its finalizers
 * and its API read it (leaf_00dc6590.cpp, vm-core.cpp's hksi_lua_gc): a
 * thread's state as the finalizers' context swap reads it, the collector's
 * part of the global state from +0x58, and its thread for finalizers made
 * when first needed. */
#ifndef TLG_HKS_GC_H
#define TLG_HKS_GC_H

#include <setjmp.h>

#include "tlg_hks.h"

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
 * thread's name and the closure of a C function with a name pushed (its
 * body not written) */
lua_State *FUN_00dc6a30(lua_State *s);
extern HksString D_598c060;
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

/* derived name: the collector's thread for finalizers, made when first
 * needed (FUN_00dc6590, and hksi_lua_gc's restart): a new thread of the
 * collector's state, named, with the finalizers' wrapper pushed on it, and
 * popped from the state it was made on */
static inline void makeFinalizerThread(GarbageCollector00dc6590 *collector)
{
    if (!collector->finalizer) {
        collector->finalizer = FUN_00dc6a30(collector->state);
        reinterpret_cast<HksThread00dc6590 *>(collector->finalizer)->name = &D_598c060;
        hksi_hks_pushnamedcclosure(collector->finalizer,
                                   &GarbageCollector::luaWrapper_finalizeUserdata,
                                   "&GarbageCollector::luaWrapper_finalizeUserdata");
        hksi_lua_pop(collector->state, 1);
    }
}

#endif
