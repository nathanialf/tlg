/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_profiler.h"

/* derived names: the global state as the finalizer reads it (tlg_hks.h's
 * HksGlobal; the fields join it when the shared header is next opened):
 * the collector from +0x58 (HksCollector, FUN_00dc6470 takes its address),
 * its budget's floor at +0x58 and what is left of it at +0x5c, the weight
 * of a userdata found marked again (gcWeights.traverseUserdata, +0x80), at
 * +0x98 -1 once the state is being closed, the thread the collector calls
 * on at +0xa0 (HksCollector's state), a flag set while every userdata is
 * finalized at +0x110, the last userdata kept (+0x198, HksGlobal's
 * unknown198) and the next one to finalize (+0x1a0), and at +0x1f0 the
 * place whose +0x8 is the global's list of userdata, the list's head as a
 * userdata */
struct Global00dc6ea0 { /* derived name */
    u8 unknown0[0x58];
    int floor;     /* +0x58 */
    int remaining; /* +0x5c */
    u8 unknown60[0x20];
    int traverseUserdata; /* +0x80 */
    u8 unknown84[0x14];
    s64 closing;      /* +0x98 */
    lua_State *state; /* +0xa0 */
    u8 unknowna8[0x68];
    int finalizingAll; /* +0x110 */
    u8 unknown114[0x84];
    HksUserdata *kept;    /* +0x198 */
    HksUserdata *pending; /* +0x1a0 */
    u8 unknown1a8[0x48];
    u8 head[0x10]; /* +0x1f0 */
};

/* derived names: the VM's memory manager as a free reads it (leaf_00dc6090.cpp's
 * HksMemory00dc6090): the bytes allocated at +0x18 and a thread at +0x50,
 * whose global's profiler is told of each block */
struct HksMemory00dc6ea0 { /* derived name */
    void *(*allocate)(void *user, void *block, size_t oldSize, size_t newSize);
    void *user;
    u8 unknown10[0x8];
    size_t used; /* +0x18 */
    u8 unknown20[0x30];
    lua_State *state; /* +0x50 */
};

/* derived names: a userdata's finalize (leaf_00dc6470.cpp) and the
 * profiler's record of a block freed (leaf_00dcaee0.cpp) */
int FUN_00dc6470(HksCollector *collector, lua_State *s, HksUserdata *userdata);
void FUN_00dcaee0(Writer00dcaee0 *writer, u64 first, int kind, u64 second);

/* externalAllocate (the name from its assertion message, MemoryManager.h of
 * the VM, line 59): the allocator's function on a block, its old size and
 * its new one, whose answer must be 8-byte aligned */
static inline void *externalAllocate(HksMemory00dc6ea0 *memory, void *block, size_t oldSize,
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

/* derived name: a block given back to a thread's memory manager */
static inline void freeBlock(lua_State *s, void *block, size_t size, int kind)
{
    HksMemory00dc6ea0 *memory = reinterpret_cast<HksMemory00dc6ea0 *>(s->global);
    if (memory->state)
        if (Writer00dcaee0 *profiler = memory->state->global->profiler)
            FUN_00dcaee0(profiler, reinterpret_cast<u64>(block), kind, size);
    memory->used -= size;
    externalAllocate(memory, block, size, 0);
}

class GarbageCollector
{
  public:
    static int luaWrapper_finalizeUserdata(lua_State *s);
};

/* GarbageCollector::luaWrapper_finalizeUserdata (the name its registration
 * in FUN_00dc6590 gives the VM): the userdata waiting for their finalizers
 * are finalized and freed, each one's weight taken from the collector's
 * budget; one found marked again is kept (back in the list). Returns 1 with
 * true (1) pushed as a number once the list is done, false (0) when the
 * budget ran out first. While the state is closed every one is finalized. */
// NONMATCHING: 608 bytes for 605, 39/143 (round 1263B, 2 compiles; the collector's address made
// before the closing test, as the base's `lea rax, [r14+0x58]` spilled at 0xdc6ec5). Left: (1) the
// budget's floor is read through the collector's spilled address here (`cmp eax, [rcx]`), off the
// global in the base (`cmp eax, [r14+0x58]`): the base's collector is not the same expression as
// the floor's field (lead: the collector a member object of the global at +0x58, GarbageCollector
// itself, its floor and remaining its first fields); (2) the base keeps `next` in r15 in both loops,
// the build in r12/r13, and the base shares one assertion block between the two frees.
int GarbageCollector::luaWrapper_finalizeUserdata(lua_State *s)
{
    Global00dc6ea0 *global = reinterpret_cast<Global00dc6ea0 *>(s->global);
    HksCollector *collector = reinterpret_cast<HksCollector *>(&global->floor);
    if (global->closing == -1) {
        global->finalizingAll = 1;
        for (HksUserdata *userdata = global->pending; userdata;) {
            HksUserdata *next = userdata->next;
            global->pending = userdata;
            FUN_00dc6470(collector, s, userdata);
            freeBlock(global->state, userdata, userdata->flags >> 10, 0x1b);
            userdata = next;
        }
        global->finalizingAll = 0;
    } else {
        for (HksUserdata *userdata = global->pending; userdata;) {
            HksUserdata *next = userdata->next;
            int remaining;
            if (userdata->flags & 1) {
                global->kept = userdata;
                userdata->flags &= ~1ull;
                global->pending = next;
                remaining = global->remaining - global->traverseUserdata;
            } else {
                global->kept->next = next;
                global->pending = userdata;
                const int weight = FUN_00dc6470(collector, s, userdata);
                const size_t size = userdata->flags >> 10;
                next = userdata->next;
                freeBlock(global->state, userdata, size, 0x1b);
                global->pending = next;
                remaining = global->remaining - weight;
            }
            if (remaining < global->floor) {
                pushNumber(s, 0);
                return 1;
            }
            global->remaining = remaining;
            userdata = next;
        }
        global->kept =
            reinterpret_cast<HksUserdata *>(reinterpret_cast<Global00dc6ea0 *>(s->global)->head);
    }
    pushNumber(s, 1);
    return 1;
}
