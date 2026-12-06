/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_profiler.h"

/* derived names: the VM's memory manager, the head of the global state as
 * an allocation reads it (tlg_hks.h's HksGlobal has the function, its user
 * data and the peak; the fields join it when the shared header is next
 * opened): the bytes allocated at +0x18, their peak at +0x20 and a thread
 * at +0x50, whose global's profiler is told of each block */
struct HksMemory00dc6090 { /* derived name */
    void *(*allocate)(void *user, void *block, size_t oldSize, size_t newSize);
    void *user;
    u8 unknown10[0x8];
    size_t used; /* +0x18 */
    size_t peak; /* +0x20 */
    u8 unknown28[0x28];
    lua_State *state; /* +0x50 */
};

/* derived names: the collector (leaf_00dc4c50.cpp's HksMarker, tlg_hks.h's
 * HksCollector) as its two stacks read it: the thread it raises an error on
 * at +0x48, the memory manager at +0x58, the stack of values to traverse
 * from +0x78 (values, count, room) and the stack of tables from +0x90
 * (tables, room, count) */
struct HksGray00dc6090 { /* derived name */
    u8 unknown0[0x48];
    lua_State *state; /* +0x48 */
    u8 unknown50[0x8];
    HksMemory00dc6090 *memory; /* +0x58 */
    u8 unknown60[0x18];
    HksObject *values;    /* +0x78 */
    size_t valueCount;    /* +0x80 */
    size_t valueCapacity; /* +0x88 */
    HksTable **tables;    /* +0x90 */
    size_t tableCapacity; /* +0x98 */
    size_t tableCount;    /* +0xa0 */
};

/* derived names: the profiler's records of a block allocated and of a block
 * freed (leaf_00dcb060.cpp, leaf_00dcaee0.cpp) and the error raised with
 * the value at the stack's top (its body not written) */
void FUN_00dcb060(Writer00dcaee0 *writer, u64 first, u8 kind, u64 second);
void FUN_00dcaee0(Writer00dcaee0 *writer, u64 first, u8 kind, u64 second);
int FUN_00db3c80(lua_State *state, int code);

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

/* derived name: a block of a kind from the memory manager, null when there
 * is none: the profiler told, the bytes counted and their peak kept */
static inline void *allocateBlock(HksMemory00dc6090 *memory, size_t size, u8 kind)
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
static inline void freeBlock(lua_State *s, void *block, size_t size, u8 kind)
{
    HksMemory00dc6090 *memory = reinterpret_cast<HksMemory00dc6090 *>(s->global);
    if (memory->state)
        if (Writer00dcaee0 *profiler = memory->state->global->profiler)
            FUN_00dcaee0(profiler, reinterpret_cast<u64>(block), kind, size);
    memory->used -= size;
    externalAllocate(memory, block, size, 0);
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

/* FUN_00dc6090: a value pushed on the collector's stack of values to
 * traverse, the stack's room doubled (32 values at first) when it is full:
 * a new block (kind 25) asked for until there is one, the memory error
 * raised each time there is none, the values copied and the old block
 * freed. derived name */
// NONMATCHING: 487 bytes for 487, 119/122 single-unit (round 926E, 4 compiles): one class, the retry loop's
// rotation. The base's allocation block is the loop's header, entered by a jump, with its own schedule (the
// manager's load, the two zeros, the size, the user data's load, the call); this build rotates the loop on the
// header's exit to the assertion (LoopRotation.cpp: the header is an exiting block), the two copies of the
// call are merged again by the code generator and the manager's first load stays before the loop. Measured
// (a throwaway diagnostic, not saved): with the assertion's failure not leaving the loop in the unit's stage
// the loop is not rotated and that block is the base's instruction for instruction. Lead: what keeps the
// header from being an exiting block in the unit's stage (cookbook 17980; every site of the memory error,
// sixteen functions, has the base's unrotated form).
void FUN_00dc6090(void *gray, const HksObject *value)
{
    HksGray00dc6090 *g = static_cast<HksGray00dc6090 *>(gray);
    const size_t room = g->valueCapacity;
    if (g->valueCount == room) {
        const size_t capacity = room ? room * 2 : 32;
        HksObject *old = g->values;
        while (!(g->values = static_cast<HksObject *>(
                     allocateBlock(g->memory, capacity * sizeof(HksObject), 25))))
            raiseMemoryError(g->state);
        if (old) {
            memcpy(g->values, old, g->valueCount * sizeof(HksObject));
            freeBlock(g->state, old, g->valueCapacity * sizeof(HksObject), 25);
        }
        g->valueCapacity = capacity;
    }
    g->values[g->valueCount] = *value;
    ++g->valueCount;
}

/* FUN_00dc6280: a table pushed on the collector's stack of tables, the
 * stack's room doubled (8 tables at first) when it is full, as the stack of
 * values (kind 26). derived name */
// NONMATCHING: 487 bytes for 487, 116/119 single-unit (round 926E, 4 compiles): FUN_00dc6090's residual, the
// retry loop rotated in this build and not in the base (cookbook 17980).
void FUN_00dc6280(void *gray, HksTable *table)
{
    HksGray00dc6090 *g = static_cast<HksGray00dc6090 *>(gray);
    const size_t room = g->tableCapacity;
    if (g->tableCount == room) {
        const size_t capacity = room ? room * 2 : 8;
        HksTable **old = g->tables;
        while (!(g->tables = static_cast<HksTable **>(
                     allocateBlock(g->memory, capacity * sizeof(HksTable *), 26))))
            raiseMemoryError(g->state);
        if (old) {
            memcpy(g->tables, old, g->tableCount * sizeof(HksTable *));
            freeBlock(g->state, old, g->tableCapacity * sizeof(HksTable *), 26);
        }
        g->tableCapacity = capacity;
    }
    g->tables[g->tableCount] = table;
    ++g->tableCount;
}
