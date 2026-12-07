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

#endif
