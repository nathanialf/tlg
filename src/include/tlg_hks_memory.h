/* src/include/tlg_hks_memory.h: the script VM's memory manager as its
 * allocations and frees read it (MemoryManager.h, the header its assertion
 * names): the head of the global state, its allocator and the bytes it
 * counts, and the inlined externalAllocate and free of a block
 * (leaf_00dc6090.cpp, leaf_00dc7100.cpp), a block asked for, given back on a
 * thread, and the memory error. */
#ifndef TLG_HKS_MEMORY_H
#define TLG_HKS_MEMORY_H

#include "tlg_hks.h"
#include "tlg_hks_profiler.h"

/* derived names: the VM's memory manager, the head of the global state as
 * an allocation reads it (tlg_hks.h's HksGlobal has the function, its user
 * data and the peak; the fields join it when the shared header is next
 * opened): the bytes allocated at +0x18, their peak at +0x20 and a thread
 * at +0x50, whose global's profiler is told of each block; the white
 * of a new object at +0x10 and the list of objects at +0x30 */
struct HksMemory00dc6090 { /* derived name */
    void *(*allocate)(void *user, void *block, size_t oldSize, size_t newSize);
    void *user;
    int white; /* +0x10, the collector's current white, a new object's head (FUN_00dbdce0) */
    u8 unknown14[0x4];
    size_t used; /* +0x18 */
    size_t peak; /* +0x20 */
    u8 unknown28[0x8];
    struct HksGcHead *objects; /* +0x30, the collected objects, each new one linked first */
    u8 unknown38[0x18];
    lua_State *state; /* +0x50 */
};

/* derived names: a collected object's head as its allocation writes it, its
 * size above bit 10 with the white and the kind below (FUN_00dc7100 reads
 * them back), and its link in the memory manager's list */
struct HksGcHead {
    u64 flags;
    HksGcHead *next;
};

/* derived names: the profiler's records of a block allocated and of a block
 * freed (leaf_00dcb060.cpp, leaf_00dcaee0.cpp) */
void FUN_00dcb060(Writer00dcaee0 *writer, u64 first, int kind, u64 second);
void FUN_00dcaee0(Writer00dcaee0 *writer, u64 first, int kind, u64 second);

/* externalAllocate (the name from its assertion message, MemoryManager.h of
 * the VM, line 59): the allocator's function on a block, its old size and
 * its new one, whose answer must be 8-byte aligned */
static inline void *externalAllocate(HksMemory00dc6090 *memory, void *block, size_t oldSize,
                                     size_t newSize)
{
    void *allocation = memory->allocate(memory->user, block, oldSize, newSize);
    if (!(((size_t)allocation & 0x7) == 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xab100901, "((hksSize)allocation & 0x7) == 0", "externalAllocate",
               "Havok Script requires allocations to be at least 8-byte aligned",
               "D:\\trico\\engine\\anzu\\external\\havok\\HavokScriptVM-2013.3.0\\build/../"
               "source/Debugger/../Platform/String/../../virtualMachine/String/../Memory/"
               "MemoryManager.h",
               59);
        __builtin_trap();
    }
    return allocation;
}

/* derived name: a block of a kind given back to the memory manager: the
 * profiler told, the bytes counted down */
static inline void freeBlock(HksMemory00dc6090 *memory, void *block, size_t size, int kind)
{
    if (memory->state)
        if (Writer00dcaee0 *profiler = memory->state->global->profiler)
            FUN_00dcaee0(profiler, reinterpret_cast<u64>(block), kind, size);
    memory->used -= size;
    externalAllocate(memory, block, size, 0);
}

/* derived name: the error raised with the value at the stack's top (its
 * body not written) */
int FUN_00db3c80(lua_State *state, int code);

/* derived name: a block of a kind from the memory manager, null when there
 * is none: the profiler told, the bytes counted and their peak kept */
static inline void *allocateBlock(HksMemory00dc6090 *memory, size_t size, int kind)
{
    void *block = externalAllocate(memory, 0, 0, size);
    if (block) {
        if (Writer00dcaee0 *profiler = memory->state->global->profiler)
            FUN_00dcb060(profiler, reinterpret_cast<u64>(block), kind, size);
        memory->used += size;
        memory->peak = memory->peak > memory->used ? memory->peak : memory->used;
    }
    return block;
}

/* derived name: a block given back to a thread's memory manager */
static inline void freeBlock(lua_State *s, void *block, size_t size, int kind)
{
    freeBlock(reinterpret_cast<HksMemory00dc6090 *>(s->global), block, size, kind);
}

/* derived name: the memory error raised on a thread (code -200) with the
 * global's message for it (the value at +0x358, index 21 of the values from
 * +0x208) pushed; the word at +0x140 of the global cleared first */
static inline void raiseMemoryError(lua_State *s)
{
    *reinterpret_cast<int *>(reinterpret_cast<u8 *>(s->global) + 0x140) = 0;
    HksObject *top = s->top;
    *top = s->global->unknown208[21];
    s->top = top + 1;
    FUN_00db3c80(s, -200);
}

/* derived names: the global state as the collector's step reads it (its
 * head the memory manager, tlg_hks_memory.h): the collector at +0x58 (its
 * mode, saved and set to 0x80000000 around a full collection, and the
 * budget of a step at +0x5c), the two factors of the budget at +0x94 and
 * +0x16c, the memory manager whose bytes are compared with the threshold at
 * +0xb0, the collector stopped at +0x170, the function asked before a
 * collection (non-zero when it freed memory itself) at +0x178 with its user
 * data at +0xa0, and the debt counted down by each allocation at +0x188 */
struct HksGcStep00dbdce0 { /* derived name */
    u8 unknown0[0x58];

    struct Collector { /* +0x58, derived name */
        int mode;
        int budget; /* +0x5c */
    } collector;

    int stepBudget; /* +0x60, a step's budget, the factor times the multiplier (hksi_lua_gc) */
    u8 unknown64[0x30];
    int stepFactor; /* +0x94 */
    u8 unknown98[0x8];
    void *beforeCollectUser; /* +0xa0 */
    u8 unknowna8[0x8];
    HksMemory00dc6090 *memory; /* +0xb0 */
    u8 unknownb8[0xb0];
    int pause;     /* +0x168, the collector's pause (hksi_lua_gc's setpause) */
    int stepScale; /* +0x16c, the step multiplier (hksi_lua_gc's setstepmul) */
    bool stopped;  /* +0x170 */
    u8 unknown171[0x7];
    int (*beforeCollect)(void *user); /* +0x178 */
    size_t threshold;                 /* +0x180 */
    int debt;                         /* +0x188 */
};

/* derived name: a step of the collector (mode 0 with no budget) or a full
 * collection (mode 2, budget -1); non-zero when a cycle ended (hksi_lua_gc's
 * step returns it) */
int FUN_00dc31a0(void *collector, lua_State *s, int mode, int budget);

/* derived name: the collector's step taken when an allocation's cost runs
 * the debt out and the memory in use is past the threshold, unless the
 * function asked first frees memory itself */
static inline void checkCollector(lua_State *s, HksGlobal *global, int cost)
{
    HksGcStep00dbdce0 *g = reinterpret_cast<HksGcStep00dbdce0 *>(global);
    if ((g->debt -= cost) <= 0 && g->memory->used > g->threshold && !g->stopped) {
        g->debt = 317;
        if (!(g->beforeCollect && g->beforeCollect(g->beforeCollectUser))) {
            g->collector.budget = g->stepScale * g->stepFactor * 317;
            FUN_00dc31a0(&g->collector, s, 0, 0);
        }
    }
}

/* derived name: a full collection after a failed allocation, unless the
 * function asked first frees memory itself */
static inline void collectForMemory(lua_State *s)
{
    HksGcStep00dbdce0 *g = reinterpret_cast<HksGcStep00dbdce0 *>(s->global);
    HksGcStep00dbdce0::Collector *collector = &g->collector;
    if (!(g->beforeCollect && g->beforeCollect(g->beforeCollectUser))) {
        const int mode = collector->mode;
        collector->mode = 0x80000000;
        FUN_00dc31a0(collector, s, 2, -1);
        collector->mode = mode;
    }
}

#endif
