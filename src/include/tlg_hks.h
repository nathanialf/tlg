/* Havok Script, the game's Lua-derived script VM. Its own strings name
 * lua_State and hks; the other names here are derived. */
#ifndef TLG_HKS_H
#define TLG_HKS_H

#include <setjmp.h>
#include <stddef.h>

#include "tlg_libc.h"
#include "tlg_types.h"

/* derived name: the VM's report of a failed assertion and its trap, out of
 * line (hks_assert.cpp: the link inlines it at every call; cookbook 17980) */
void hksAssertFailed(unsigned id, const char *expression, const char *function, const char *message,
                     const char *file, int line);

/* derived name: the VM's halt, a trap, out of line (hks_halt.cpp): the link
 * inlines it at its calls (the panic's `ud2` at 0xddbb50); in the panic's
 * own unit it is a call that returns, so the panic is not known never to
 * return where hksi_hks_error calls it (0xdb3f07, the timer's end after it) */
void hksHalt();

/* A value on the VM's stack: a type tag, then the value (16 bytes). The tags
 * the bytes show: 0 nil, 1 a boolean, 3 a number (a float), 8 a thread.
 * derived name. */
struct HksObject {
    int type; /* derived name */
    /* +0x4 is padding: a value passed by value hands its type in a 32-bit
     * register (FUN_00db84e0's `mov esi, [rcx]`) */

    union {
        int boolean;                 /* derived name */
        float number;                /* derived name */
        void *pointer;               /* derived name */
        u64 integer;                 /* derived name: tag 2 (FUN_00da9020), a constant's index */
        struct HksTable *table;      /* derived name: tag 5 */
        struct HksStruct *structure; /* derived name: tag 12 */
    } value;                         /* derived name */
};

/* derived name: the VM's copy of one value to another: the source's
 * address is taken first, then the destination's (the base forms them in
 * that order at every copy of hksi_lua_remove's loop: 0xded440, 0xdebc10,
 * 0xdd3290, 0xde92f0). */
#define HKS_SET_OBJECT(destination, source)                                                        \
    do {                                                                                           \
        const HksObject *from_ = (source);                                                         \
        HksObject *to_ = (destination);                                                            \
        *to_ = *from_;                                                                             \
    } while (0)

/* The VM's state as far as the bytes read it: the stack top at +0x48, the
 * slot the next pushed value takes, and at +0x50 the base of the running C
 * function's frame, its first argument (the count of arguments is top - base:
 * FUN_008f38f0, FUN_00e7d500; FUN_00845520 reads the first). */
struct lua_State;
struct HksGlobal;
struct HksTable;

/* derived names: a weak table met while marking, its weakness (1 weak
 * values, 2 weak keys) and the table */
struct HksWeakTableEntry { /* derived name */
    unsigned mode;
    HksTable *table; /* +0x8 */
};

/* derived names: the collector, the part of the global state from +0x58
 * (HksGlobal::collector; FUN_00dc6090, FUN_00dc6470, FUN_00dc31a0 and
 * FUN_00dc6590 take its address), as its step, its marking, its stacks and
 * its finalizers read it */
struct HksCollector { /* derived name */
    /* +0x0 and +0x4: the bound the work left may not fall under (saved and
     * set to 0x80000000 around a full collection) and the work left in the
     * running step, each object's weight taken from it */
    int floor;
    int remaining;
    int stepBudget; /* +0x8, a step's budget, the factor times the multiplier (hksi_lua_gc) */

    /* +0xc: the collector's weights, twelve ints that getgcweights copies
     * out (FUN_00dea130) and setgcweights copies back (FUN_00de9ef0); their
     * names are the strings of the table at 0x16bba30, in the same order */
    struct HksGcWeights {
        int removeString;
        int finalizeUserdataNoMM;
        int finalizeUserdataGcMM;
        int cleanCoroutine;
        int removeWeak;
        int markObject;
        int traverseString;
        int traverseUserdata;
        int traverseCoroutine;
        int traverseWeakTable;
        int freeChunk;
        int sweepTraverse;

        /* the weights a collector starts from (setgcweights builds them
         * before it reads its table, FUN_00de9ef0: the constants at
         * 0x14e8c20 and 0x1547650) */
        HksGcWeights()
            : removeString(60), finalizeUserdataNoMM(84), finalizeUserdataGcMM(120),
              cleanCoroutine(24), removeWeak(60), markObject(12), traverseString(3),
              traverseUserdata(4), traverseCoroutine(4), traverseWeakTable(4), freeChunk(192),
              sweepTraverse(12)
        {
        }

        /* calculateScale (the name from its assertion message;
         * leaf_00dc30b0.cpp) */
        int calculateScale() const;
    } weights;

    int stepFactor; /* +0x3c */
    /* +0x40: the jump an error of the collector takes (FUN_00dc6590, when
     * the finalizers stop before the list is done), -1 while the state is
     * closed (FUN_00dc6ea0) */
    jmp_buf *errorJump;
    /* +0x48: the thread the collector runs on, the user data of the
     * function asked before a collection */
    lua_State *state;
    /* +0x50: the thread the finalizers run on, made when first needed
     * (FUN_00dc6590), marked after the running one */
    lua_State *finalizer;
    HksGlobal *memory; /* +0x58, the global state's head, its memory manager */
    /* +0x60: the collector's phase, 1 while it marks (FUN_00db9c70) */
    int gcState;
    u8 unknown64[0x14];
    /* +0x78 and +0x90: the stack of values to traverse (values, count,
     * room) and the stack of tables (tables, room, count) */
    HksObject *values;
    size_t valueCount;
    size_t valueCapacity;
    HksTable **tables;
    size_t tableCapacity;
    size_t tableCount;
    /* +0xa8: the stack of the weak tables met (its entries, count and
     * room) */
    HksWeakTableEntry *weakTables;
    int weakTableCount;
    int weakTableCapacity;
    int finalizingAll; /* +0xb8, set while every userdata is finalized */
    u8 unknownbc[0x4];
    /* +0xc0, derived name: the value a new key will hold, kept alive while
     * the table grows for the key (FUN_00dbccb0: set unless the collector
     * has an error jump, its type cleared after) */
    HksObject storedValue;
    /* +0xd0 and +0xd8: the list of the marked threads, first and last
     * (linked through lua_State::nextThread), and +0xe0 a thread of it the
     * list is split after when the finalizers fail (FUN_00dc6590: the part
     * after it moved to the front, it the last) */
    lua_State *firstThread;
    lua_State *lastThread;
    lua_State *splitThread;
    /* +0xe8: a value the collector keeps alive while the object that will
     * hold it is allocated (FUN_00dbac50: a structure's backing table),
     * its type cleared after, and by the memory error */
    HksObject keptValue;
    /* +0xf8: a pointer the code generator saves and sets back when it is
     * destroyed (FUN_00da4250) */
    void *unknownf8;
    u8 unknown100[0x10];
    int pause;     /* +0x110, the collector's pause (hksi_lua_gc's setpause) */
    int stepScale; /* +0x114, the step multiplier (hksi_lua_gc's setstepmul) */
    bool stopped;  /* +0x118 */
    u8 unknown119[0x7];
    /* +0x120: the function asked before a collection, given the thread at
     * +0x48 (non-zero when it freed memory itself) */
    int (*beforeCollect)(void *user);
    size_t threshold; /* +0x128, the memory in use a step waits for */
    int debt;         /* +0x130, counted down by each allocation's cost */
    /* +0x134: how many slots of the old table of strings the sweep has
     * passed, cleared when the table grows (FUN_00dd06f0) */
    u32 sweptSlots;
    u8 unknown138[0x8];
    /* +0x140 and +0x148: the last userdata the finalizer kept, its place
     * taken by a new userdata linked after it (FUN_00dba890), and the next
     * userdata to finalize (FUN_00dc6ea0, FUN_00dc6590) */
    struct HksUserdata *keptUserdata;
    struct HksUserdata *pendingUserdata;
};

/* The state the VM's threads share, as far as the bytes read it: the main
 * thread at +0x200 (FUN_00deceb0 compares the running thread with it) and an
 * array of values from +0x208 indexed by a value's type tag plus 27
 * (FUN_00dedab0). derived name. */
struct HksGlobal {
    /* +0x0, +0x8, derived names: the VM's allocation function (Lua's
     * lua_Alloc: user data, block, old size, new size), null for the
     * default FUN_00d95b00, and its user data (FUN_00ddd240, FUN_00de8760:
     * a file handle made through them) */
    void *(*allocate)(void *user, void *block, size_t size, size_t newSize);
    void *allocateUser;
    /* +0x10, derived name: the collector's current white, the head of
     * each new object takes it (FUN_00dbdce0, FUN_00d98ac0) */
    int white;
    u8 unknown14[0x4];
    /* +0x18, derived name: the bytes the blocks it gave hold, lowered as
     * each is given back (FUN_00d9e3b0: `sub [r14+0x18], r13` before the
     * call) */
    size_t used;
    /* +0x20, derived name: the most memory ever allocated, in bytes
     * (hksi_hks_dumpstats prints it in kilobytes: FUN_00dd5f90) */
    u64 peakMemory;
    u8 unknown28[0x8];
    /* +0x30, derived name: the collected objects, each new one linked
     * first (FUN_00dbdce0, FUN_00d98ac0) */
    struct HksGcHead *objects;
    u8 unknown38[0x18];
    /* +0x50, derived name: a thread whose global's profiler is told of a
     * block given back (FUN_00d9e3b0: its +0x10, then that one's +0x4a0,
     * handed to FUN_00dcaee0) */
    lua_State *memoryThread;
    /* +0x58, derived name: the collector (HksCollector above) */
    HksCollector collector;

    /* +0x1a8, derived name: the table of the VM's strings FUN_00db9de0
     * makes a string in (FUN_00dd06f0) */
    struct HksStringTable {
        /* +0x0, derived name: the slots, a power of two of them, each a
         * string or null (FUN_00dd06f0) */
        struct HksString **slots;
        /* +0x8 and +0xc, derived names: the strings in it and the mask of
         * its slots' count (hksi_hks_dumpstats prints the count of slots,
         * the mask plus one: FUN_00dd5f90) */
        int count;
        u32 mask;
    } strings;

    u8 unknown1b8[0x8];
    /* +0x1c0, derived name: which of the VM's three loops runs a script
     * function (vm_resume: FUN_00dd7f90 switches on it to FUN_0149ada0,
     * FUN_014a29e0 or FUN_014a8fa0) */
    int vmLoop;
    /* +0x1c4, derived name: the seed of the next table's hash, two added
     * for each new table (FUN_00db9340) */
    int tableSeed;

    /* +0x1c8, derived name: the registry, its table linked as "Registry"
     * (FUN_00dd2900), the value debug.getregistry pushes (FUN_00deb2b0) */
    HksObject registry;
    /* +0x1d8, derived name: the structure types by id, the first id 1
     * (FUN_00daaed0, FUN_00dba2b0) */
    struct HksStructurePrototype **structuresById;
    /* +0x1e0 and +0x1e2, derived names: the count of structure types
     * defined and the room of the array by id, doubled when full; a new
     * one's id is the count plus one, below 0x400 (FUN_00db2d40) */
    u16 structureCount;
    u16 structureCapacity;
    u8 unknown1e4[0x4];
    /* +0x1e8, derived name: the structure types by name (their
     * prototypes, userdata, under the names' strings), the table the
     * structure library's "isdefined" looks a name up in (FUN_00de02e0) */
    struct HksTable *structureTypes;
    /* +0x1f0, derived name: the place whose +0x8 is the list of
     * userdata, the list's head as a userdata (FUN_00dc6ea0) */
    u8 userdataHead[0x8];
    /* +0x1f8, derived name: the list of userdata, each new one linked first
     * (FUN_00dba890) */
    struct HksUserdata *userdata;
    lua_State *mainThread; /* +0x200, derived name */
    /* +0x208 to +0x498, derived name: the metamethods' names by event
     * (0 for getTableWeakness's mode, FUN_00db9f20; 15 for __gc,
     * FUN_00dc6470) and the type names from index 27 */
    HksObject unknown208[41];
    /* +0x498, derived name: the debugger print hands the arguments to
     * (FUN_00debd90), null without one */
    struct HksDebugger *debugger;
    /* +0x4a0, derived name: the profiler's writer (tlg_hks_profiler.h), null
     * without one (FUN_00de5050) */
    struct Writer00dcaee0 *profiler;
    /* +0x4a8 to +0x4ec, derived names: the API timer's state (HksApiTimer
     * below, from the entry and exit of every timed API function, the
     * first of them FUN_00d91880): two signed counters, the second set to
     * 0 for the call and its value put back at the end; the counter read
     * last; the cycles and the calls counted for each counter while it is
     * negative */
    s64 apiCounter;   /* +0x4a8, decremented for each call, incremented at its end */
    s64 apiCounter2;  /* +0x4b0 */
    u64 apiLastCycle; /* +0x4b8 */
    s64 apiCycles;    /* +0x4c0 */
    s64 apiCycles2;   /* +0x4c8 */
    u8 unknown4d0[0x18];
    int apiCalls;  /* +0x4e8 */
    int apiCalls2; /* +0x4ec */
    u8 unknown4f0[0x8];
    int userdataCount; /* +0x4f8, derived name: counted up for each new userdata (FUN_00dba890) */
    int rehashCount; /* +0x4fc, derived name: counted up for each table grown for a new key (FUN_00dbccb0) */
    int unknown500; /* +0x500, derived name: counted up for each string FUN_00db9de0 makes */
    u8 unknown504[0x4];
    int tableCount; /* +0x508, derived name: counted up for each new table (FUN_00db9340) */
    u8 unknown50c[0x4c];

    /* +0x558, derived name: the compiler's settings loadstring hands to
     * the loader (FUN_00dbe6c0); compilerSettings sets +0x558 and +0x568
     * (FUN_00de9e70) */
    struct HksCompilerSettings {
        int emitStruct; /* derived name: option "emit_struct" (0 disable, 1 enable) */
        u8 unknown4[0xc];
        int globalMemoization; /* +0x10, derived name: option "global_memoization" */
    } compilerSettings;

    u8 unknown56c[0x14];
    /* +0x580, derived name: the function an unprotected error calls before
     * the panic (hksi_hks_error), null for none */
    void (*errorHook)(lua_State *state);
    u8 unknown588[0x10];
    /* +0x598, derived name: the function the VM prints through, given the
     * state and a format (hksi_hks_dumpstats: FUN_00dd5f90) */
    typedef void (*PrintFunction)(lua_State *state, const char *format, ...);
    PrintFunction print;
};

static_assert(offsetof(HksGlobal, vmLoop) == 0x1c0, "HksGlobal::vmLoop");

/* derived names: the debugger as print reaches it: the state it is
 * printing for (+0x8, set for the outermost print), its user data (+0x18,
 * handed to FUN_00d91230 first), the depth of nested prints (+0x20) and
 * the line the running function stopped at (+0x38, FUN_00d91040). A stop
 * in the VM's loop (FUN_00d92e50) keeps the state's marked call (its
 * level at +0x24, -2 for none, and its instruction at +0x30) and whether
 * it set the state's flag (+0x28), the instruction it stopped at (+0x48),
 * and frees the registry reference at +0x0 (-2 after) */
struct HksDebugger {
    int reference; /* +0x0 */
    u8 unknown4[0x4];
    lua_State *state; /* +0x8 */
    u8 unknown10[0x8];
    void *user;        /* +0x18 */
    int depth;         /* +0x20 */
    int savedLevel;    /* +0x24 */
    bool setDebugging; /* +0x28 */
    u8 unknown29[0x7];
    const u32 *savedPc; /* +0x30 */
    int line;           /* +0x38 */
    u8 unknown3c[0xc];
    const u32 *stopPc; /* +0x48 */
};

static_assert(offsetof(HksDebugger, line) == 0x38 && offsetof(HksDebugger, savedPc) == 0x30 &&
                  offsetof(HksDebugger, stopPc) == 0x48,
              "HksDebugger::line");

/* A call's record as the state keeps them (0x18 bytes, from +0x18 of the
 * state): the frame's base first (FUN_00db5b50). derived name. */
struct HksCallInfo {
    HksObject *base;    /* derived name */
    const u32 *savedPc; /* +0x8, derived name: the calling function's next instruction */
    /* +0x10, derived name: the tail calls the record stands for, each
     * counted as a level by hksi_lua_getstack (FUN_00dd3450) */
    short tailcalls;
    short
        unknown12; /* +0x12, derived name: counted back from the next record's base with the function's slot (FUN_00ddb700) */
    /* +0x14, derived name: the results the caller wants, -1 for all of
     * them (vm_resume: FUN_00dd7f90 moves as many and fills the rest with
     * nil) */
    int wantedResults;
};

static_assert(offsetof(HksCallInfo, wantedResults) == 0x14 && sizeof(HksCallInfo) == 0x18,
              "HksCallInfo::wantedResults");

struct lua_State {
    u8 unknown0[0x10];
    HksGlobal *global; /* +0x10, derived name */
    /* +0x18, +0x20 and +0x28, derived names: the first call's record, the
     * end of the records' room (FUN_00dbb560 grows them) and the running
     * one's (the running call's depth is their difference, FUN_00dba890,
     * FUN_00db5b50); the first one's address is what FUN_00dbb2e0 takes,
     * the same register as callDepth's load of it (FUN_00dbeb50) */
    HksCallInfo *callInfos;
    HksCallInfo *callInfoLimit;
    HksCallInfo *callInfo;
    /* +0x30 to +0x40, derived names: the running function's next
     * instruction, another one kept for the call at the depth at +0x40
     * (FUN_00ddb700) */
    const u32 *pc;
    const u32 *unknown38;
    int unknown40;
    u8 unknown44[0x4];
    HksObject *top;   /* derived name */
    HksObject *base;  /* derived name */
    HksObject *last;  /* +0x58, derived name: the end of the stack's room */
    HksObject *stack; /* +0x60, derived name: the first value FUN_00dd2900 links */
    /* +0x68, derived name: the open upvalues, as Lua's openupval (their
     * values moved with the stack, FUN_00dbb2e0) */
    struct HksUpvalue *openUpvalues;
    /* +0x70, derived name: the globals' table, its value linked as "Global
     * Table" (FUN_00dd2900), the value LUA_GLOBALSINDEX reaches */
    HksObject globalTable;
    /* +0x80, derived name: the slot LUA_ENVIRONINDEX sets to the running
     * function's environment (indexToHksObjectSafe) */
    HksObject environment;
    /* +0x90, derived name: the jump an error raised on the thread takes
     * (hksi_hks_error: longjmp with the error's code), null outside a
     * protected call */
    jmp_buf *errorJump;
    /* +0x98, derived name: below 2 a running thread may yield (FUN_00ded070:
     * "attempt to yield across metamethod/C-call boundary" from 2 up) */
    int unknown98;
    u8 unknown9c[0xc];
    struct HksString
        *name; /* +0xa8, derived name: the state's name (hksi_hks_getname, FUN_00d964f0) */
    u8 unknownb0[0x8];
    /* +0xb8, derived name: the next thread in the collector's list of
     * marked threads (HksCollector::firstThread) */
    lua_State *nextThread;
    /* +0xc0, derived name: the thread's state as coroutine.status reads it
     * (FUN_00decef0): 1 suspended unless its frame is empty, 2 normal, 3
     * suspended, 4 dead */
    int status;
    /* +0xc4, derived name: the API timer's mark (HksApiTimer below): 0
     * through a timed call, put back at its end unless it reads -500 then */
    int apiTimerMark;
    u8 unknownc8[0x14];
    /* +0xdc, derived name: set while the debugger has the state stopped
     * (FUN_00d92e50, FUN_00d92a10) */
    bool debugging;
};

static_assert(offsetof(lua_State, debugging) == 0xdc, "lua_State::debugging");

/* The time-stamp counter, read through inline assembly as the script VM's
 * API timer reads it (the base joins the halves as `mov eax, eax; shl rdx,
 * 32; or`, the low half widened from its 32 bits, at every site of
 * FUN_00d91880's family; the compiler's __rdtsc() joins its 64-bit copies
 * of rax and rdx without that widening; docs/DECISIONS.md D34; the asm
 * emits the read itself and steers nothing). derived name. */
inline u64 hksReadTimeStampCounter()
{
    u32 low;
    u32 high;
    __asm__ __volatile__("rdtsc" : "=a"(low), "=d"(high));
    return low | (static_cast<u64>(high) << 32);
}

/* The VM's timer of an API call, a scope from just after the call's
 * argument checks to its return (FUN_00d91880, FUN_00db6f40,
 * FUN_00db84e0): at the start the cycles since the counter's last read
 * counted for each of the global's two counters that is negative, the
 * first counter decremented, the second and the state's mark set to 0; at
 * the end, unless the mark reads -500, the cycles counted for the first,
 * the first counter incremented and the second counter and the mark put
 * back. derived name. */
class HksApiTimer
{
  public:
    explicit HksApiTimer(lua_State *s)
        : state(s), global(s->global), savedCounter2(global->apiCounter2),
          savedMark(s->apiTimerMark)
    {
        const u64 now = hksReadTimeStampCounter();
        const s64 mask = global->apiCounter >> 63;
        const s64 mask2 = global->apiCounter2 >> 63;
        const s64 elapsed = now - global->apiLastCycle;
        global->apiCycles += elapsed & mask;
        global->apiCycles2 += elapsed & mask2;
        global->apiCalls += mask & 1;
        global->apiCalls2 += mask2 & 1;
        --global->apiCounter;
        global->apiCounter2 = 0;
        global->apiLastCycle = now;
        state->apiTimerMark = 0;
    }

    ~HksApiTimer()
    {
        if (state->apiTimerMark == -500)
            return;
        const u64 now = hksReadTimeStampCounter();
        global->apiCycles += now - global->apiLastCycle;
        ++global->apiCalls;
        ++global->apiCounter;
        global->apiCounter2 = savedCounter2;
        global->apiLastCycle = now;
        state->apiTimerMark = savedMark;
    }

  private:
    lua_State *state;
    HksGlobal *global;
    s64 savedCounter2;
    int savedMark;
};

/* A string as the VM holds it: its length in the low 62 bits of the word
 * at +0x8 (the top two bits are not the length), its hash (hashString in
 * tlg_hks_string.h, read back by FUN_00e81bd0) at +0x10, its characters from
 * +0x14 (FUN_00db6f40). derived name. */
struct HksString {
    u8 unknown0[0x8];
    u64 lengthAndFlags; /* derived name */
    u32 hash;           /* +0x10, derived name */
    char data[1];       /* +0x14, derived name */

    /* derived name: the length, the word's low 62 bits */
    size_t length() const
    {
        return lengthAndFlags & 0x3fffffffffffffff;
    }
};

/* derived name: the string of a text in the VM's table of strings
 * (FUN_00dd06f0, leaf_00dd06f0.cpp): found there when it is in it already,
 * else the string given (made from the text when null) put in */
HksString *FUN_00dd06f0(HksGlobal::HksStringTable *strings, lua_State *state, HksString *made,
                        const char *text, size_t length, u32 hash);

/* A table and a structure as FUN_00db84e0 reads them: the metatable each
 * must lack for a raw store (+0x10 of a table, +0x20 of a structure; the
 * word's low bit set when the metatable is a structure: FUN_00d96dd0). derived
 * names. */
struct HksNode;

struct HksTable {
    /* derived name: the collected object's head, its low bit the
     * collector's mark (FUN_00dba130) */
    u64 flags;
    void *next;      /* +0x8, derived name: the next collected object (FUN_00db9340) */
    void *metatable; /* +0x10, derived name: null without one (FUN_00d96dd0) */
    /* +0x18, derived name: the global's next seed of a table's hash
     * (FUN_00db9340), shifted up four: the low four bits the metamethods'
     * cache (cleared by a store, as Lua's `flags = 0`), the 28 above a
     * shift register stepped with it (stepCacheAndSeed, tlg_hks_table.h) */
    int seed;
    /* +0x1c to +0x30, derived names: the hash part (its nodes, null
     * without one, and the mask of their count) and the array part (its
     * values and their count; FUN_00db9130) */
    u32 mask;
    HksNode *nodes;
    HksObject *array;
    u32 arraySize;
    HksNode *lastFree; /* +0x38, derived name: the hash part's last free node (FUN_00db9340) */
};

/* derived names: a node of a table's hash part, its key and value; the
 * nodes' next links are kept before the nodes, the link of node i at index
 * ~i (FUN_00db9130) */
struct HksNode {
    HksObject key;
    HksObject value;
};

/* hksi_hks_getname (the name from its assertion message;
 * leaf_00d964f0.cpp): a state's name */
const char *FUN_00d964f0(lua_State *s);

/* derived name: Lua's luaH_getn, the length of a table (leaf_00db9aa0.cpp) */
unsigned FUN_00db9aa0(HksTable *table);

/* The table's source and the metatables' header, as their assertions pass
 * them (`__FILE__` in Table.cpp: prepareForReffing, FUN_00dba130; in
 * MetaTable.h: getTableWeakness, FUN_00db9f20). derived names. */
#define HKS_TABLE_FILE                                                                             \
    "D:\\trico\\engine\\anzu\\external\\havok\\HavokScriptVM-2013.3.0\\build/../source/"           \
    "virtualMachine/ksTable/Table.cpp"
#define HKS_METATABLE_FILE                                                                         \
    "D:\\trico\\engine\\anzu\\external\\havok\\HavokScriptVM-2013.3.0\\build/../source/"           \
    "Debugger/../Platform/String/../../virtualMachine/MetaTable.h"

/* derived name: the marker a table prepared for luaL_ref keeps in its
 * first array slot as a string's value (leaf_00dba130.cpp) */
extern HksString D_598c450;

/* derived names: the table's resize to an array and a hash part of given
 * sizes and the collector's barrier that makes a marked table gray again
 * (their bodies not written; FUN_00dba130, FUN_00dbb1c0) */
void FUN_00dbd7a0(HksTable *table, lua_State *s, int arraySize, int hashSize);
void FUN_00dc6280(HksCollector *collector, HksTable *table);

/* isUsedForReffing (the name from its assertions' text), inlined: whether
 * the table was prepared for luaL_ref, the marker in its first slot */
inline bool isUsedForReffing(const HksTable *table, lua_State *s)
{
    return table->arraySize != 0 && table->array[0].value.pointer == &D_598c450 &&
           (table->array[0].type & 0xf) == 4;
}

/* derived names: a structure prototype (the VM's messages: "Conflict when
 * loading structure prototype '%s'", "Attempt to create a struct instance
 * with a backing table, which isn't enabled in the prototype."): its count
 * of slots, the meta slot's flag at +0x8, whether its instances may have a
 * backing table (the proxytable option, other keys than its slots) at +0xc,
 * its id at +0x14 (coded in a typed register's check, the index plus one in
 * HksGlobal::structuresById), its name (a string, at +0x18; FUN_00de0a90)
 * and its slots from +0x20, 24 bytes each, their count first: each slot's
 * name, for a slot of type 12 the id of the structure it holds, the type it
 * holds (0 any), whether it is one of the three every prototype starts with
 * (3, 1 and 2; 0 a declared slot), its own place among the slots and its
 * index among the structure's words (FUN_00db8650, FUN_00db99b0) */
struct HksStructSlot {
    HksString *name;
    u16 structure; /* +0x8 */
    u8 type;       /* +0xa */
    u8 unknownb;
    int internal; /* +0xc, the slot is skipped by next unless 0 (FUN_00db99b0) */
    u8 position;  /* +0x10 */
    u8 index;     /* +0x11 */
    u8 unknown12[0x6];
};

struct HksStructurePrototype {
    size_t slotCount;
    int meta;               /* +0x8, set by a 'meta' slot's definition (FUN_00db28a0) */
    int allowsBackingTable; /* +0xc */
    int unknown10;          /* +0x10 */
    u16 id;                 /* +0x14 */
    u8 unknown16[0x2];
    HksString *name;        /* +0x18 */
    HksStructSlot slots[1]; /* +0x20, slotCount of them */

    /* derived name: the slot at an 8-bit index (FUN_00dd13d0's walk:
     * `movzx ecx, r15b` over its 64-bit counter) */
    const HksStructSlot &slot(u8 index) const
    {
        return slots[index];
    }

    /* derived name: the name of the slot at an 8-bit index, read from the
     * prototype (0xdd126c: `mov rax, [r13+rcx*8+0x20]`) */
    HksString *slotName(u8 index) const
    {
        return slots[index].name;
    }
};

/* derived names: the structure, its type at +0x18; its words from +0x10 in
 * blocks of eight, the first word of each block holding the type tags of
 * the block's words, one byte each (FUN_00db8650) */
struct HksStruct {
    u8 unknown0[0x10];
    /* +0x10: the words run on past it (the type, the metatable and the
     * table are words 1 to 3) */
    u64 words[1];
    HksStructurePrototype *type; /* +0x18 */
    void *metatable;             /* +0x20, derived name: null without one (FUN_00d96dd0) */
    HksTable *table; /* +0x28, derived name: its table, null without one (FUN_00d96ff0) */

    /* derived name: the word at an index and its type tag (the byte of its
     * block's first word), as a value: the structure's own reads of a
     * slot's value (structureGet, FUN_00db99b0) take it so, the nil's words
     * at their join then set type first (`xor eax, eax; mov edx, 0` at
     * 0xdb8776 and 0xdb9a86); the VM's loop that writes it into a value it
     * holds (FUN_00db8210's structureGetKey) uses structureWord */
    HksObject slotValue(size_t index) const
    {
        HksObject value;
        value.value.pointer = reinterpret_cast<void *>(words[index]);
        value.type = reinterpret_cast<const u8 *>(words)[index / 8 * 64 + index % 8] & 0xf;
        return value;
    }
};

/* derived names: a table's or a structure's raw store of a value under a
 * key (FUN_00d9c0e0 for a table, FUN_013be510 for a structure) and the
 * store through the metamethods (FUN_00dc8b40, the table passed by
 * value: FUN_00db84e0 hands its words in rsi and rdx); their bodies not
 * written */
void FUN_00d9c0e0(HksTable *table, lua_State *state, const HksObject *key, const HksObject *value);
void FUN_013be510(HksStruct *structure, lua_State *state, const HksObject *key,
                  const HksObject *value);
void FUN_00dc8b40(lua_State *state, HksObject table, const HksObject *key, const HksObject *value,
                  int unknown);

/* derived name: a table's raw read of the value under a key (FUN_00d9bf30,
 * its body not written; the value returned in rax and rdx) */
HksObject FUN_00d9bf30(HksTable *table, const HksObject *key);

/* derived names: a structure's word at an index and its type tag (the
 * byte of the block's first word), and the structure's raw read of the
 * value under a key: a named slot's for a string key (tag 4), else its
 * table's, nil (both words 0) without a table (FUN_00db8650) */
inline void structureWord(const HksStruct *structure, size_t index, HksObject &value)
{
    value.type = reinterpret_cast<const u8 *>(structure->words)[index / 8 * 64 + index % 8] & 0xf;
    value.value.pointer = reinterpret_cast<void *>(structure->words[index]);
}

inline HksObject structureGet(const HksStruct *structure, const HksObject *key)
{
    HksObject value;
    if ((key->type & 0xf) == 4) {
        const HksStructurePrototype *type = structure->type;
        for (size_t i = 0; i < type->slotCount; ++i) {
            if (type->slots[i].name == key->value.pointer) {
                return structure->slotValue(type->slots[i].index);
            }
        }
    }
    if (HksTable *table = structure->table) {
        value = FUN_00d9bf30(table, key);
    } else {
        value.value.pointer = 0;
        value.type = 0;
    }
    return value;
}

/* derived name: the VM's nil object, what a lookup that finds nothing
 * reads (leaf_00d96dd0.cpp) */
extern const HksObject D_1557370;

/* derived name (getKey): a copy of the value under a key in a table's hash part, the key
 * hashed by its value's address (`p ^ p >> 5 ^ p >> 8` under the mask), a
 * node's key compared by the value and the tag, both read (`&`, not `&&`); the nil object when
 * there is none or no hash part */
static inline HksObject getKey(const HksTable *table, const HksObject key)
{
    const HksNode *nodes = table->nodes;
    if (nodes) {
        const u64 p = reinterpret_cast<u64>(key.value.pointer);
        const HksNode *node = &nodes[table->mask & (p ^ (p >> 5) ^ (p >> 8))];
        do {
            if ((node->key.value.pointer == key.value.pointer) &
                ((node->key.type & 0xf) == (key.type & 0xf)))
                return node->value;
            node = reinterpret_cast<HksNode *const *>(nodes)[~(node - nodes)];
        } while (node);
    }
    return D_1557370;
}

/* derived name (Lua's luaH_getnum): a copy of the value under a number key
 * in a table, its array part's slot when the key is a whole number in
 * range, else its hash part's (hashed by its integer value), the nil object
 * when there is none; by value in getKey's form: the base forms the found
 * value's two addresses, word first for the nil object (0xdc8532 `lea rbx,
 * D+8; lea rax, D`) */
static inline HksObject getNumber(const HksTable *table, float key)
{
    const HksObject *array = table->array;
    if (array) {
        const int index = static_cast<int>(key);
        if (static_cast<float>(index) == key && static_cast<u32>(index - 1) < table->arraySize)
            return array[static_cast<u32>(index - 1)];
    }
    const HksNode *nodes = table->nodes;
    if (nodes) {
        const HksNode *node = &nodes[static_cast<u32>(static_cast<int>(key) & table->mask)];
        do {
            if ((node->key.type & 0xf) == 3 && node->key.value.number == key)
                return node->value;
            node = reinterpret_cast<HksNode *const *>(nodes)[~(node - nodes)];
        } while (node);
    }
    return D_1557370;
}

/* getTableWeakness (the name from its assertion message, MetaTable.h),
 * inlined: the weakness its metatable's mode string gives a table (1 for a
 * 'v', weak values, 2 for a 'k', weak keys), the metatable a table's (the
 * first event's name looked up in it) or a structure's (FUN_00dc74e0);
 * weak values are not allowed in a table used by luaL_ref */
/* derived names: a structure's metamethod for an event (FUN_00dc74e0, the
 * named slot's word, else its table's value under the global's key) and
 * Lua's luaT_gettmbyobj, an object's metamethod (FUN_00ddc390) */
HksObject FUN_00dc74e0(HksGlobal *global, const HksStruct *structure, int event);
HksObject FUN_00ddc390(lua_State *state, const HksObject object, int event);

/* One entry of a library's table of C functions, a name and its function,
 * the table ending in a null entry (the tables at 0x16bc8b0 to 0x16bd100 that
 * FUN_00ddc6b0 registers under a library's name). derived name. */
struct HksLibraryEntry {
    const char *name;                  /* derived name */
    int (*function)(lua_State *state); /* derived name */
};

/* derived names: the number a value holds (FUN_00db6f40), whether it holds
 * one (FUN_00db70c0), and the argument error naming the type expected
 * (FUN_00dd38c0); their bodies are not written */
float FUN_00db6f40(lua_State *state, const HksObject *value);
int FUN_00db70c0(lua_State *state, const HksObject *value);
void FUN_00dd38c0(lua_State *state, int argument, const char *type);

/* derived names: an argument's number (0 past the frame's top) and whether
 * it holds one, its slot found again each time */
inline float toNumber(lua_State *state, int argument)
{
    const HksObject *value = state->base + (argument - 1);
    return value < state->top ? FUN_00db6f40(state, value) : 0;
}

inline bool isNumber(lua_State *state, int argument)
{
    const HksObject *value = state->base + (argument - 1);
    return value < state->top && FUN_00db70c0(state, value);
}

/* The VM's core source, as its assertions pass it (`__FILE__` in
 * vm-core.cpp, which defines hksi_lua_createtable: FUN_00d91880). derived
 * name. */
#define HKS_VM_CORE_FILE                                                                           \
    "D:\\trico\\engine\\anzu\\external\\havok\\HavokScriptVM-2013.3.0\\build/../source/"           \
    "virtualMachine/vm-core.cpp"

/* The VM's object source and its call's inline file, as their assertions
 * pass them (`__FILE__` in hksObject.cpp: hks_obj_rawset, FUN_00db8af0;
 * in vm-core.inl: vm_call, FUN_00d95e60). derived names. */
#define HKS_OBJECT_FILE                                                                            \
    "D:\\trico\\engine\\anzu\\external\\havok\\HavokScriptVM-2013.3.0\\build/../source/"           \
    "virtualMachine/hksObject.cpp"
#define HKS_VM_CORE_INL_FILE                                                                       \
    "D:\\trico\\engine\\anzu\\external\\havok\\HavokScriptVM-2013.3.0\\build/../source/"           \
    "virtualMachine/Compiler/../vm-core.inl"

/* The VM's source file, as its assertions pass it (`__FILE__` in
 * vm-aux.cpp, which defines luaL_checknumber). derived name. */
#define HKS_VM_AUX_FILE                                                                            \
    "D:\\trico\\engine\\anzu\\external\\havok\\HavokScriptVM-2013.3.0\\build/../source/"           \
    "virtualMachine/vm-aux.cpp"

/* The VM's debugger source, as its assertions pass it (`__FILE__` in
 * vm-debug.cpp). derived name. */
#define HKS_VM_DEBUG_FILE                                                                          \
    "D:\\trico\\engine\\anzu\\external\\havok\\HavokScriptVM-2013.3.0\\build/../source/"           \
    "virtualMachine/Debug/vm-debug.cpp"

/* The VM's network debugger source, as its assertions pass it (`__FILE__`
 * in NetworkDebugger.cpp, which defines hks_lookupusereventid:
 * FUN_00de4aa0). derived name. */
#define HKS_NETWORK_DEBUGGER_FILE                                                                  \
    "D:\\trico\\engine\\anzu\\external\\havok\\HavokScriptVM-2013.3.0\\build/../source/"           \
    "Debugger/NetworkDebugger.cpp"

/* derived names: the network debugger, the debugger's user object (+0x18
 * of HksDebugger), as the user events read it: up to MAX_NUM_USER_EVENTS
 * records of 0x28 bytes from +0x580 (each one's type, the index of its
 * option name, whether a duration event is active, cleared when it is
 * made, and its name, cut to 32 characters), and their count,
 * m_userEventCount, at +0xf80 (the member names from the assertions of
 * CreateUserEvent and hks_beginuserevent; FUN_00de48b0, FUN_00de4aa0,
 * FUN_00de5050) */
#define MAX_NUM_USER_EVENTS 64

struct HksUserEvent {
    int m_type;                 /* 2 HKS_PROFILE_DURATION_EVT (hks_beginuserevent's assertion) */
    bool m_durationEventActive; /* +0x4 */
    char name[33];              /* +0x5 */
};

struct HksNetworkDebugger {
    u8 unknown0[0x580];
    HksUserEvent userEvents[MAX_NUM_USER_EVENTS];
    int m_userEventCount;

    /* CreateUserEvent (the name from its assertion message;
     * NetworkDebugger.cpp): a new user event's index */
    int CreateUserEvent(const char *name, int kind);

    /* derived name: the record of a user event's index, null past the
     * count (FUN_00de5050, the assertion "uec" of hks_beginuserevent) */
    HksUserEvent *GetUserEvent(int id)
    {
        return id < m_userEventCount ? &userEvents[id] : 0;
    }
};

/* CreateUserEvent (its home NetworkDebugger.cpp): the next record
 * given the kind and the name, cut to 32 characters; its index */
inline int HksNetworkDebugger::CreateUserEvent(const char *name, int kind)
{
    const int id = m_userEventCount++;
    if (!(m_userEventCount < MAX_NUM_USER_EVENTS)) {
        hksAssertFailed(0x341f1331, "m_userEventCount < MAX_NUM_USER_EVENTS", "CreateUserEvent",
                        "Too many user events.", HKS_NETWORK_DEBUGGER_FILE, 2117);
    }
    HksUserEvent &event = userEvents[id];
    event.m_type = kind;
    event.m_durationEventActive = false;
    char *copy = event.name;
    const size_t length = strlen(name) + 1;
    memcpy(copy, name, length <= sizeof(event.name) ? length : sizeof(event.name));
    copy[sizeof(event.name) - 1] = 0;
    return id;
}

/* hks_createuserevent (the name from its assertion message; its home
 * NetworkDebugger.cpp, no copy of it in the executable): a new user event
 * of the VM's debugger, its index (FUN_00de48b0) */
inline int hks_createuserevent(lua_State *s, const char *name, int kind)
{
    if (!(name != 0)) {
        hksAssertFailed(0xfeafca69, "name != NULL", "hks_createuserevent",
                        "Events must have a non-null name", HKS_NETWORK_DEBUGGER_FILE, 2197);
    }
    return static_cast<HksNetworkDebugger *>(s->global->debugger->user)
        ->CreateUserEvent(name, kind);
}

/* hks_lookupusereventid (the name from its assertion message; its home
 * NetworkDebugger.cpp, inlined into its caller by the link): the index of
 * the debugger's user event of a name, -1 when there is none */
int hks_lookupusereventid(lua_State *s, const char *name);

/* luaL_checknumber (the name from its assertion message), inlined into
 * every caller (no out-of-line copy is in the executable: FUN_00dbf3f0,
 * FUN_00de6b60 to FUN_00de7c90): the first argument's number; when it is 0
 * and the argument holds no number, the argument error. The state must not
 * be null: the assertion prints the VM's message and stops on a trap. */
inline float luaL_checknumber(lua_State *s, int argument)
{
    if (!(s != 0)) {
        hksAssertFailed(0x1a10f4a2, "s != NULL", "luaL_checknumber",
                        "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 343);
    }
    float number = toNumber(s, argument);
    if (number == 0 && !isNumber(s, argument))
        FUN_00dd38c0(s, argument, "number");
    return number;
}

/* luaL_error (the name from its assertion message, vm-aux.cpp; its body not
 * written): the message formatted and raised as the state's error. Its
 * result is 64 bits wide (the signedness is not shown): a library function's
 * `return luaL_error(...)` converts it to the function's int, so where that
 * return merges with others the call is not a sibling call and the
 * conversion emits nothing (FUN_00dbe1e0, FUN_00de9110: `call`, then the
 * shared return); alone before its return it is one (FUN_00de43b0,
 * FUN_00de7e90) */
long FUN_00dbe320(lua_State *state, const char *format, ...);

/* derived name: the argument error with a message (FUN_00dd3450, its body
 * not written) */
void FUN_00dd3450(lua_State *state, int argument, const char *message);

/* luaL_checkany (the name from its assertion message), inlined: the
 * argument error "value expected" past the frame's top. */
inline void luaL_checkany(lua_State *s, int argument)
{
    if (!(s != 0)) {
        hksAssertFailed(0x131123a2, "s != NULL", "luaL_checkany",
                        "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 301);
    }
    if (!(s->base + argument - 1 < s->top))
        FUN_00dd3450(s, argument, "value expected");
}

/* derived name: an argument's type, -1 past the frame's top; the tag's low
 * four bits, 9 and 10 read as 6 */
inline int typeOf(lua_State *state, int argument)
{
    const HksObject *value = state->base + (argument - 1);
    if (!(value < state->top))
        return -1;
    int type = value->type & 0xf;
    return type == 9 || type == 10 ? 6 : type;
}

/* derived name: Lua's lua_tolstring by its value: the string a value reads
 * as and its length, a number made a string in its slot (FUN_00db6b20,
 * leaf_00db6b20.cpp); null and the length 0 for any other value */
const char *FUN_00db6b20(lua_State *state, HksObject *value, size_t *length);

/* hksi_luaL_checklstring (the name from its assertion message), inlined:
 * an argument's string and its length; the argument error "string" when the
 * argument holds none */
inline const char *hksi_luaL_checklstring(lua_State *s, int argument, size_t *length)
{
    if (!(s != 0)) {
        hksAssertFailed(0x1a10f3a2, "s != NULL", "hksi_luaL_checklstring",
                        "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 323);
    }
    HksObject *value = s->base + (argument - 1);
    const char *string = value < s->top ? FUN_00db6b20(s, value, length) : 0;
    if (!string)
        FUN_00dd38c0(s, argument, "string");
    return string;
}

/* hksi_hksL_checktable (the name from its assertion message), inlined: the
 * argument error "table/struct" unless the argument is a table (5) or a
 * struct (12) */
inline void hksi_hksL_checktable(lua_State *s, int argument)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x1f0924a2, "s != NULL", "hksi_hksL_checktable",
               "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 423);
        __builtin_trap();
    }
    /* the type read for each test (`cmp ecx, 5; sete` and `cmp ecx, 0xc;
     * sete`, each beside the test for 9 and 10 at 0xdeda2d) */
    if (typeOf(s, argument) != 5 && typeOf(s, argument) != 12)
        FUN_00dd38c0(s, argument, "table/struct");
}

/* derived name: an argument's truth: false past the frame's top, for nil
 * (tag 0) and for a false boolean (tag 1), true for any other value (0x46b0d0
 * to 0x46b0fa: the slot made null past the top, `and 0xf; je`, `cmp 1; jne`,
 * `cmp [rcx+8], 0; setne`). The slot is a select of null past the top and
 * the type is read under the same test, so the branch is on the frame's
 * test and the select stays for the loads (`cmovae; jae` on one compare,
 * 19 sites of the base, FUN_00a44f20's form); with the slot made null in a
 * branch and tested for null, the test is threaded and the type read from
 * the frame (`jae` alone) */
inline bool toBoolean(lua_State *state, int argument)
{
    const HksObject *slot = state->base + (argument - 1);
    const HksObject *value = slot < state->top ? slot : 0;
    const int type = slot < state->top ? value->type & 0xf : 0;
    bool truth = false;
    if (type != 0) {
        truth = true;
        if (type == 1)
            truth = value->value.boolean != 0;
    }
    return truth;
}

/* derived name: an argument's truth as an int answer, 0 past the frame's top
 * and for nil or a false boolean. The base holds an int that never was a bool
 * where FUN_00b16bd0 has it in line: a 32-bit 0 ahead of the test of the
 * frame's top (0xb16be4), the slot made null past the top (0xb16c4b to
 * 0xb16c4f), the way out with that 0 (0xb16c6a), the answer tested as an int
 * (0xb16ca1). toBoolean() is the form whose answer is a bool */
inline int truthOfArgument(lua_State *state, int argument)
{
    const HksObject *slot = state->base + (argument - 1);
    const HksObject *value = slot < state->top ? slot : 0;
    if (slot >= state->top)
        return 0;
    const int type = value->type & 0xf;
    bool truth = false;
    if (type != 0) {
        truth = true;
        if (type == 1)
            truth = value->value.boolean != 0;
    }
    return truth;
}

/* derived name: the count of the running function's arguments (the frame's
 * top less its base, `sub; shr 4` at 0xe73a57) */
inline int argumentCount(lua_State *state)
{
    return state->top - state->base;
}

/* derived name: pushes nil (tag 0) on the stack, its value left alone */
inline void pushNil(lua_State *state)
{
    HksObject *top = state->top;
    top->type = 0;
    state->top = top + 1;
}

/* derived name: pushes a boolean (tag 1) on the stack */
inline void pushBoolean(lua_State *state, bool b)
{
    HksObject *top = state->top;
    top->value.boolean = b;
    top->type = 1;
    state->top = top + 1;
}

/* derived name: pushes an integer as a number (tag 3), Lua's
 * lua_pushinteger */
inline void pushInteger(lua_State *state, int integer)
{
    HksObject *top = state->top;
    top->value.number = integer;
    top->type = 3;
    state->top = top + 1;
}

/* derived name: Lua's lua_createtable by its arguments: pushes a new table
 * with room for `arrayCount` array and `hashCount` hash entries
 * (FUN_00d91880) */
void FUN_00d91880(lua_State *state, int arrayCount, int hashCount);

/* derived name: Lua's luaV_settable by its arguments: table[key] = value
 * (FUN_00db84e0) */
void FUN_00db84e0(lua_State *state, HksObject *table, HksObject *key, HksObject *value);

/* derived name: Lua's lua_settable(state, -3): the table under the key and
 * the value on the stack's top gets the value at the key, then the key and
 * the value are popped (0x8eb424 to 0x8eb438) */
inline void setTable(lua_State *state)
{
    HksObject *top = state->top;
    FUN_00db84e0(state, top - 3, top - 2, top - 1);
    state->top -= 2;
}

/* derived name: pushes a number (tag 3) on the stack */
inline void pushNumber(lua_State *state, float number)
{
    HksObject *top = state->top;
    top->value.number = number;
    top->type = 3;
    state->top = top + 1;
}

/* derived names: the block a full userdata's value follows (0x20 bytes,
 * not traced), Lua's lua_touserdata: an argument's light userdata (tag 2)
 * as it is, a full userdata's (tag 7) value past its block, else null
 * (null past the frame's top: 0xe7f3e2 to 0xe7f3f9). The full userdata's
 * value is counted in bytes past the block (toUserdata): an inbounds step
 * from the loaded pointer, which a caller's null test is threaded past
 * (0xe76fc5: the tag-7 arm skips the test the tag-2 arm makes) */
struct HksUserdata {   /* derived name */
    u64 flags;         /* derived name: the low bit cleared when it is made (FUN_00dba890) */
    HksUserdata *next; /* +0x8, derived name: the next in the global's list */
    void *environment; /* +0x10, derived name: the table getfenv reads (FUN_00db7b30) */
    void *metatable;   /* +0x18, derived name: null without one (FUN_00d96dd0) */
};

/* A script function (tag 9) and a C function (tag 10) as getfenv reads
 * them: each one's environment's table at +0x18 (FUN_00db7b30, a case of
 * its own for each). derived names. */
struct HksClosure {
    u8 unknown0[0x10];
    struct HksProto *proto; /* +0x10, derived name: the function's code (FUN_00ddb700) */
    void *environment;      /* derived name */
    u8 unknown20;           /* +0x20, cleared when the function is made (FUN_00dbc360) */
    /* +0x21, derived name: its code's constants, a pointer stored
     * unaligned (FUN_00dbc360 copies it from the code) */
    u8 constants[0x8];
    /* +0x29, derived name: its instructions, a pointer stored unaligned
     * up to +0x30 (vm_resume: FUN_00dd7f90 starts a coroutine's function
     * from it) */
    u8 code[0x8];
    /* +0x31, derived names: what a call reads of the function's code
     * (FUN_00dbb6b0): the values its frame needs (+0x31), its flags (+0x33:
     * 2 takes varargs, 4 wants them in a table) and its fixed parameters
     * (+0x34) */
    u32 maxStack : 16;
    u8 flags;
    u8 numParams;
    u8 unknown35[0x3];
    /* +0x38, derived name: its upvalues, as many as its code's count
     * (FUN_00d96220) */
    struct HksUpvalue *upvalues[1];
};

static_assert(offsetof(HksClosure, code) == 0x29 && offsetof(HksClosure, flags) == 0x33 &&
                  offsetof(HksClosure, upvalues) == 0x38,
              "HksClosure::code");

/* derived name: an upvalue of a script function: the value it reaches at
 * +0x20 (FUN_00d96220) */
struct HksUpvalue {
    u8 unknown0[0x20];
    HksObject *value; /* derived name */
    HksUpvalue *next; /* +0x28, derived name: the next open one (FUN_00dbb2e0) */
};

/* derived names: a script function's code as FUN_00ddb700 reads it: its
 * instructions (4 bytes each) from +0x20, its debug information at +0x48
 * (null without one): the count of its local variables at +0x38 and their
 * records from +0x40: the name (a string), the first instruction and the
 * last that see it */
struct HksLocalVariable {
    HksString *name; /* +0x0 (FUN_00db1c80) */
    int startPc;     /* +0x8 */
    int endPc;       /* +0xc: set when its block is left (FUN_00dae7e0) */

    ~HksLocalVariable() {} /* the compiler's stack of them: the empty walk at 0xda3e17 */
};

struct HksDebugInfo {
    int lineDefined; /* +0x0, derived name: the line the function is defined on (FUN_00dcb620) */
    /* +0x4 to +0x10, derived names: the last line, the count of the line
     * numbers and the numbers, one for each instruction (FUN_00d97c30) */
    int lastLineDefined;
    u32 lineInfoCount;
    int *lineInfo;
    /* +0x18 and +0x20, derived names: the count of its upvalues' names
     * and the names (FUN_00d96220) */
    int upvalueNameCount;
    HksString **upvalueNames;
    HksString *source; /* +0x28, derived name: a string the collector marks (FUN_00dc57d0) */
    HksString *name;   /* +0x30, derived name: what hksi_hks_setfname sets (FUN_00db6800) */
    int localVariableCount;
    HksLocalVariable *localVariables;
};

struct HksProto {
    u8 unknown0[0x10];
    u16 upvalueCount; /* +0x10, derived name (FUN_00d96220) */
    /* +0x12, derived name: below it a register named by a MOVE (opcode 7)
     * is a local variable (FUN_00ddacb0) */
    u16 unknown12;
    /* +0x14 and +0x15, derived names: its fixed parameters and its flags
     * (FUN_00d97c30) */
    u8 numParams;
    u8 flags;
    u8 unknown16[0x2];
    u32 codeSize; /* +0x18, derived name: the count of its instructions (FUN_00df0950, FUN_00ddacb0) */
    u8 unknown1c[0x4];
    u32 *code;
    /* +0x28 to +0x40, derived names: its constants (16-byte values) and the
     * functions defined in it, each count first (FUN_00dc57d0) */
    int constantCount;
    HksObject *constants;
    int protoCount;
    HksProto **protos;
    HksDebugInfo *debugInfo;
};

static_assert(offsetof(HksProto, flags) == 0x15 && offsetof(HksProto, codeSize) == 0x18 &&
                  offsetof(HksDebugInfo, lineInfo) == 0x10 &&
                  offsetof(HksDebugInfo, upvalueNameCount) == 0x18,
              "HksProto::flags");

/* Lua's lua_Debug as far as the bytes read it: the depth of the call it
 * describes at +0x240, and +0x244, which must be 0 to reach its locals
 * (FUN_00ddb700). */
struct lua_Debug {
    /* the fields hksi_lua_getstack resets (FUN_00dd3450, FUN_00dd41f0,
     * FUN_00dca9c0), named as Lua 5.1 names them where the offsets agree;
     * derived names */
    int event;
    const char *name;     /* +0x8 */
    const char *namewhat; /* +0x10 */
    const char *what;     /* +0x18 */
    const char *source;   /* +0x20 */
    int currentline;      /* +0x28 */
    int nups;             /* +0x2c */
    int linedefined;      /* +0x30 */
    int unknown34;        /* +0x34 */
    int unknown38;
    int unknown3c;
    char short_src[0x200]; /* +0x40 */
    int i_ci;              /* +0x240 */
    int unknown244;        /* derived name */
};

/* hksi_lua_getstack (the name from its assertion message), inlined: the
 * call `level` levels below the running one (a record's tail calls count
 * as levels) described in `ar` (its record's depth, and whether it is
 * inside the record's tail calls), 0 when there are not that many; `ar`
 * is reset first, after the state's assertion (the order FUN_00dca9c0's
 * bytes show) */
inline int hksi_lua_getstack(lua_State *s, int level, lua_Debug *ar)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x23238436, "s != NULL", "hksi_lua_getstack",
               "Parameter 's' must be a valid state pointer", HKS_VM_DEBUG_FILE, 851);
        __builtin_trap();
    }
    ar->name = 0;
    ar->namewhat = "";
    ar->what = 0;
    ar->source = 0;
    ar->currentline = -1;
    ar->nups = 0;
    ar->linedefined = 0;
    ar->unknown38 = -1;
    ar->unknown3c = -1;
    ar->short_src[0] = 0;
    ar->i_ci = -1;
    ar->unknown244 = -1;
    if (level < 0)
        return 0;
    for (int i = s->callInfo - s->callInfos; i >= 0; --i) {
        const int calls = s->callInfos[i].tailcalls + 1;
        if (level < calls) {
            ar->unknown244 = level > 0;
            ar->i_ci = i;
            return 1;
        }
        level -= calls;
    }
    return 0;
}

/* derived name: hksi_lua_getinfo by its arguments (FUN_00d908f0, its body
 * not written) */
int FUN_00d908f0(lua_State *s, const char *what, lua_Debug *ar);

struct HksCClosure {
    u8 unknown0[0x10];
    /* +0x10, derived name: the C function called (callCFunction, inlined
     * in vm_resume: FUN_00dd7f90) */
    int (*function)(lua_State *s);
    void *environment;  /* derived name */
    short upvalueCount; /* +0x20, derived name (FUN_00d96220) */
    /* +0x22, derived name: bit 0 set, its time not counted apart from the
     * API call's (callCFunction, inlined in vm_resume: FUN_00dd7f90) */
    u8 flags;
    u8 unknown23[0x5];
    HksString *name; /* +0x28, derived name: what hksi_hks_setfname sets (FUN_00db6800) */
    HksObject
        upvalues[1]; /* +0x30, derived name: the pseudo-indices below LUA_GLOBALSINDEX reach them */
};

static_assert(offsetof(HksCClosure, function) == 0x10 && offsetof(HksCClosure, flags) == 0x22 &&
                  offsetof(HksCClosure, upvalues) == 0x30,
              "HksCClosure::function");

/* derived name: Lua's lua_isuserdata: whether an argument holds a full
 * (tag 7) or a light (tag 2) userdata (false past the frame's top) */
inline bool isUserdata(lua_State *state, int argument)
{
    const HksObject *value = state->base + (argument - 1);
    if (!(value < state->top))
        return false;
    const int type = value->type & 0xf;
    return type == 7 || type == 2;
}

inline void *toUserdata(lua_State *state, int argument) /* derived name */
{
    const HksObject *value = state->base + (argument - 1);
    if (!(value < state->top))
        return 0;
    const int type = value->type & 0xf;
    if (type == 7)
        return static_cast<char *>(value->value.pointer) + sizeof(HksUserdata);
    if (type == 2)
        return value->value.pointer;
    return 0;
}

/* derived name: an argument's string (FUN_00db6b20; a null value for an
 * argument past the frame's top, `cmovae rsi, rbx` at 0xe7f2eb) */
inline const char *stringOf(lua_State *state, int argument) /* derived name */
{
    HksObject *value = state->base + (argument - 1);
    if (!(value < state->top))
        value = 0;
    return FUN_00db6b20(state, value, 0);
}

/* derived names: Lua's lua_getmetatable by its arguments: whether an object
 * has a metatable, which is written to `metatable` (FUN_00d96dd0), and the
 * metatable of an argument pushed (1), else nothing pushed (0; nothing asked
 * past the frame's top) */
int FUN_00d96dd0(lua_State *state, const HksObject *object, HksObject *metatable);

inline int getMetatable(lua_State *state, int argument) /* derived name */
{
    const HksObject *object = state->base + (argument - 1);
    if (!(object < state->top))
        return 0;
    HksObject *top = state->top;
    if (!FUN_00d96dd0(state, object, top))
        return 0;
    state->top = top + 1;
    return 1;
}

/* derived name: Lua's lua_pushvalue: a copy of an argument pushed */
inline void pushValue(lua_State *state, int argument)
{
    HksObject *top = state->top;
    HKS_SET_OBJECT(top, &state->base[argument - 1]);
    state->top = top + 1;
}

/* derived names: Lua's luaV_gettable by its arguments: table[key] written to
 * `value` (FUN_00db8650), and lua_gettable(state, -2): the table under the
 * key on the stack's top indexed by it, the key replaced by the value */
void FUN_00db8650(lua_State *state, const HksObject *table, const HksObject *key, HksObject *value);

inline void getTableBelow(lua_State *state) /* derived name */
{
    HksObject *top = state->top;
    FUN_00db8650(state, top - 2, top - 1, top - 1);
}

/* derived name: whether the stack's top value is a C function (tag 10;
 * false for an empty frame) */
inline bool topIsCFunction(lua_State *state)
{
    const HksObject *value = state->top - 1;
    if (!(value >= state->base))
        return false;
    return (value->type & 0xf) == 10;
}

/* The VM's API source, as its assertions pass it (`__FILE__` in the
 * file that includes lua_impl.inl). derived name. */
#define HKS_LUA_IMPL_FILE                                                                          \
    "D:\\trico\\engine\\anzu\\external\\havok\\HavokScriptVM-2013.3.0\\build/../source/"           \
    "Debugger/../Platform/String/../../virtualMachine/Kernel/../../virtualMachine/lua_impl.inl"

/* hksi_lua_pop (the name from its assertion message), inlined: n values
 * popped from the stack's top */
inline void hksi_lua_pop(lua_State *s, int n)
{
    if (!(s != 0)) {
        hksAssertFailed(0xa238a, "s != NULL", "hksi_lua_pop",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 822);
    }
    s->top -= n;
}

/* hksi_lua_xmove (the name from its assertion messages), inlined: n values
 * moved from one thread's stack's top to another's of the same global
 * state. The first of them is found from the one read of the top that the
 * count's check uses, and the loop runs until its index is n, not while it
 * is below (three sites in 0xded540: `test r15d, r15d; je`, two pointers
 * and a 64-bit index, 0xded5ff) */
inline void hksi_lua_xmove(lua_State *from, lua_State *to, int n)
{
    if (!(from != 0)) {
        hksAssertFailed(0xc00f238a, "from != NULL", "hksi_lua_xmove",
                        "Parameter 'from' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1455);
    }
    if (!(to != 0)) {
        hksAssertFailed(0xc00f238f, "to != NULL", "hksi_lua_xmove",
                        "Parameter 'to' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1456);
    }
    if (from == to)
        return;
    if (!(from->global == to->global)) {
        hksAssertFailed(0xab090580, "from->m_global == to->m_global", "hksi_lua_xmove",
                        "Parameters 'from' and 'to' must be threads of the same global state",
                        HKS_LUA_IMPL_FILE, 1463);
    }
    const HksObject *source = from->top - n;
    if (!(argumentCount(from) >= n)) {
        hksAssertFailed(0xab090581, "hksi_lua_gettop(from) >= n", "hksi_lua_xmove",
                        "There must be at least 'n' items on the stack", HKS_LUA_IMPL_FILE, 1464);
    }
    HksObject *target = to->top;
    for (size_t i = 0; i < static_cast<size_t>(n); ++i)
        *target++ = *source++;
    to->top += n;
    from->top -= n;
}

/* derived name: grows the stack's room by n values (FUN_00dbb2e0,
 * leaf_00dbb2e0.cpp) */
void FUN_00dbb2e0(HksCallInfo **callInfos, lua_State *state, int n);

/* hksi_lua_checkstack (the name from its assertion message), inlined: room
 * made for n more values */
inline void hksi_lua_checkstack(lua_State *s, int n)
{
    if (!(s != 0)) {
        hksAssertFailed(0xc238a, "s != NULL", "hksi_lua_checkstack",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1124);
    }
    if (n > 0 && s->top + n > s->last)
        FUN_00dbb2e0(&s->callInfos, s, n);
}

/* derived name: Lua's lua_topointer(state, -1): the stack's top value's
 * object for a table (5), a thread (8), a function (9, 10) or a structure's
 * object (12), a light userdata (2) as it is, a full userdata's (7) value
 * past its block, else null (null for an empty frame) */
inline void *topPointer(lua_State *state)
{
    const HksObject *value = state->top - 1;
    if (!(value >= state->base))
        value = 0;
    if (!value)
        return 0;
    switch (value->type & 0xf) {
    case 5:
    case 8:
    case 9:
    case 10:
    case 12:
        return value->value.pointer;
    case 2:
        return value->value.pointer;
    case 7:
        return static_cast<HksUserdata *>(value->value.pointer) + 1;
    default:
        return 0;
    }
}

/* hksi_lua_pushvalue (the name from its assertion message) of the
 * registry's index, inlined: a copy of the registry pushed */
inline void hksi_lua_pushRegistry(lua_State *s) /* derived name */
{
    if (!(s != 0)) {
        hksAssertFailed(0x1238a, "s != NULL", "hksi_lua_pushvalue",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 837);
    }
    HksObject *top = s->top;
    *top = s->global->registry;
    s->top = top + 1;
}

/* hksi_luaL_checktype (the name from its assertion message), inlined: the
 * argument error naming the type expected unless the argument's type (as
 * typeOf reads it) is `type`; `name` is the type's name, the constant the
 * base passes */
inline void hksi_luaL_checktype(lua_State *s, int argument, int type, const char *name)
{
    if (!(s != 0)) {
        hksAssertFailed(0x1f9924a2, "s != NULL", "hksi_luaL_checktype",
                        "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 406);
    }
    if (typeOf(s, argument) != type)
        FUN_00dd38c0(s, argument, name);
}

/* derived name: Lua's lua_settop for a count of arguments: nil pushed up to
 * the frame's base plus `count`, which becomes the top (the top read before
 * the base, as Lua's `while (L->top < L->base + idx)`: g_iofile's two
 * branches both begin with it and the base reads it once before them,
 * 0xde8bf2) */
inline void setTop(lua_State *state, int count)
{
    HksObject *top = state->top;
    HksObject *newTop = state->base + count;
    for (; top < newTop; ++top)
        top->type = 0;
    state->top = newTop;
}

/* derived name: Lua's lua_isthread: whether an argument is a thread (tag
 * 8; false past the frame's top) */
inline bool isThread(lua_State *state, int argument)
{
    const HksObject *value = state->base + (argument - 1);
    return value < state->top && (value->type & 0xf) == 8;
}

/* derived name: Lua's lua_tothread: an argument's thread (tag 8), else
 * null (null past the frame's top). The slot a select of null past the
 * top, the type read under the same test (toBoolean's form: `cmovb rcx,
 * rax; jae` on one compare, no null test after it, FUN_00decd20 and
 * FUN_00decef0) */
inline lua_State *toThread(lua_State *state, int argument)
{
    const HksObject *slot = state->base + (argument - 1);
    const HksObject *value = slot < state->top ? slot : 0;
    const int type = slot < state->top ? value->type & 0xf : 0;
    if (type == 8)
        return static_cast<lua_State *>(value->value.pointer);
    return 0;
}

/* hksi_lua_remove (the name from its assertion message), inlined: the
 * value at an index taken out, the ones above it moved down (a positive
 * index made relative to the top first). The top is read once, before the
 * frame's size (FUN_00dc1650: the top stays a pointer where two paths
 * join before the call, `mov esi, [rdx]` at 0xdc1961). A positive index
 * becomes the count of values from it to the top, the value itself
 * counted, negated: the count is a difference of two pointers (a
 * ptrdiff_t), the index taken back to an int by the assignment: the base
 * computes it in 64 bits wherever the index is the constant 1
 * (`mov esi, 0xffffffff; lea rcx, [rdx + rsi]; xor rcx, rsi` at 0xdebbcf,
 * 0xded2d8, 0xded3f8, 0xde92b2 and 0xde964e) and in 32 where it is a
 * variable (`sub edx, edi; not edx` at 0xdd3263). The loop counts the
 * int index up to zero: the base keeps a signed 64-bit counter beside the
 * address (`inc rcx; cmp rcx, -1; jl` at 0xdebc15, 0xded445, 0xdd3295 and
 * 0xde92f5), which a walk by a pointer does not give (round 1776C: its
 * exit is a pointer compare, or a 32-bit count). The loop's copy is the
 * VM's (HKS_SET_OBJECT): the source's address first, then the
 * destination's: the base walks the address written and reads the value
 * above at + 0x10 (0xded440, 0xdebc10, 0xdd3290, 0xde92f0). */
inline void hksi_lua_remove(lua_State *s, int index)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x2238a, "s != NULL", "hksi_lua_remove",
               "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 859);
        __builtin_trap();
    }
    HksObject *top = s->top;
    if (index > 0)
        index = -((top - s->base) - index + 1);
    if (!(-index > 0 && -index <= argumentCount(s))) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x111fff22, "-offset > 0 && -offset <= hks::S_API_STACK_FRAMESIZE(s)",
               "hksi_lua_remove", "Parameter 'index' is invalid", HKS_LUA_IMPL_FILE, 874);
        __builtin_trap();
    }
    for (int i = index; i < 0; ++i)
        HKS_SET_OBJECT(&top[i], &top[i + 1]);
    s->top = top - 1;
}

/* derived name: the remove of the library's public API layer (Lua's
 * lua_remove), over the same checks as hksi_lua_remove with the same
 * reports, made through the VM's reporter (hksAssertFailed) as the API
 * layer's other inlines make them. The base has both forms of the same
 * test (index -2, report 0x111fff22): this one, the report out of line at
 * the unit stage, at hksi_hks_error (`cmp ecx, 1; jle` at 0xdb3e2b),
 * FUN_00ddcf80's first remove (0xddd135) and FUN_00ddf580 (0xddf6de); the
 * report in line (hksi_lua_remove's, `cmp x, 2; jl`) at FUN_00ddcf80's
 * second (0xddd15e), FUN_00d95c10 (0xd95d54), FUN_00db4540 (0xdb46ee) and
 * FUN_00dc1650 (0xdc19e3). */
inline void lua_remove(lua_State *s, int index)
{
    if (!(s != 0)) {
        hksAssertFailed(0x2238a, "s != NULL", "hksi_lua_remove",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 859);
    }
    HksObject *top = s->top;
    if (index > 0)
        index = -((top - s->base) - index + 1);
    if (!(-index > 0 && -index <= argumentCount(s))) {
        hksAssertFailed(0x111fff22, "-offset > 0 && -offset <= hks::S_API_STACK_FRAMESIZE(s)",
                        "hksi_lua_remove", "Parameter 'index' is invalid", HKS_LUA_IMPL_FILE, 874);
    }
    for (int i = index; i < 0; ++i)
        HKS_SET_OBJECT(&top[i], &top[i + 1]);
    s->top = top - 1;
}

/* derived name: the debugger's print of the stack's values
 * (leaf_00d91230.cpp) */
void FUN_00d91230(void *user, HksDebugger *debugger, int count);

/* hksi_hks_debugprint (the name from its assertion message), inlined: the
 * frame's values handed to the debugger, if there is one, the state set
 * for the outermost print */
inline void hksi_hks_debugprint(lua_State *s, int count)
{
    if (!(s != 0)) {
        hksAssertFailed(0x89716, "s != NULL", "hksi_hks_debugprint",
                        "Parameter 's' must be a valid state pointer", HKS_VM_DEBUG_FILE, 40);
    }
    HksDebugger *debugger = s->global->debugger;
    if (debugger) {
        if (debugger->depth) {
            ++debugger->depth;
            FUN_00d91230(debugger->user, debugger, count);
            --debugger->depth;
        } else {
            debugger->state = s;
            debugger->depth = 1;
            FUN_00d91230(debugger->user, debugger, count);
            --debugger->depth;
            debugger->state = 0;
        }
    }
}

/* luaL_Buffer as the bytes lay it out: the next free character, the count
 * of pieces pushed, the state and the characters (0x200) */
struct luaL_Buffer {
    char *p;
    int lvl;
    lua_State *L;
    char buffer[0x200];
};

/* hksi_bufferToStack (FUN_00ddb460, the name from its assertion message:
 * the buffer's text flushed onto the stack, nothing returned) and, derived
 * name, Lua's lua_concat (FUN_00d94bc0, its body not written) */
void FUN_00ddb460(luaL_Buffer *b);
void FUN_00d94bc0(lua_State *state, int n);

/* hksi_luaL_buffinit (the name from its assertion message), inlined */
inline void hksi_luaL_buffinit(lua_State *s, luaL_Buffer *b)
{
    if (!(s != 0)) {
        hksAssertFailed(0x12112382, "s != NULL", "hksi_luaL_buffinit",
                        "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 252);
    }
    b->L = s;
    b->lvl = 0;
    b->p = b->buffer;
}

/* derived name: Lua's bufffree, the characters left in the buffer (the
 * base adds 0x200 to the characters' address held since buffinit) */
inline size_t bufffree(const luaL_Buffer *b)
{
    return sizeof b->buffer - (b->p - b->buffer);
}

/* Lua's luaL_addchar, the buffer flushed when it is full */
inline void luaL_addchar(luaL_Buffer *b, char c)
{
    if (bufffree(b) == 0)
        FUN_00ddb460(b);
    *b->p = c;
    ++b->p;
}

/* hksi_luaL_addlstring (the name from its assertion messages), inlined:
 * the characters added piece by piece, the buffer flushed whenever it is
 * full */
inline void hksi_luaL_addlstring(luaL_Buffer *buffer, const char *s, size_t len)
{
    if (!(buffer != 0)) {
        hksAssertFailed(0xdbc82653, "buffer", "hksi_luaL_addlstring",
                        "Parameter 'buffer' must be a valid luaL_Buffer pointer", HKS_VM_AUX_FILE,
                        105);
    }
    if (!(len == 0 || s)) {
        hksAssertFailed(0xdbc82654, "len == 0 || s", "hksi_luaL_addlstring",
                        "Parameter 's' can not be NULL unless 'len' is 0", HKS_VM_AUX_FILE, 106);
    }
    while (len) {
        size_t n = bufffree(buffer);
        if (n > len)
            n = len;
        if (n == 0) {
            FUN_00ddb460(buffer);
            continue;
        }
        memcpy(buffer->p, s, n);
        s += n;
        buffer->p += n;
        len -= n;
    }
}

/* derived name: Lua's luaL_loadfile with the compiler's settings
 * (FUN_00dd48d0, nonzero on failure; its body not written) */
int FUN_00dd48d0(lua_State *state, HksGlobal::HksCompilerSettings *settings, const char *name);

/* luaL_loadfile (the name from its assertion message), inlined: the file
 * compiled as a chunk under the global state's compiler settings */
inline int luaL_loadfile(lua_State *s, const char *name)
{
    if (!(s != 0)) {
        hksAssertFailed(0x1e633472, "s != NULL", "luaL_loadfile",
                        "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 756);
    }
    return FUN_00dd48d0(s, &s->global->compilerSettings, name);
}

/* Lua's luaL_prepbuffer: the buffer's text flushed onto the stack unless
 * it is empty, the characters' start for the next piece */
inline char *luaL_prepbuffer(luaL_Buffer *b)
{
    if (b->p != b->buffer)
        FUN_00ddb460(b);
    return b->buffer;
}

/* luaL_addsize (the name from its assertion message), inlined: n characters
 * written at the buffer's next free one counted in */
inline void luaL_addsize(luaL_Buffer *b, size_t n)
{
    if (!(n <= sizeof b->buffer)) {
        hksAssertFailed(0xdbc82656, "n <= LUAL_BUFFERSIZE", "luaL_addsize",
                        "Parameter 'n' is greater than the max buffer size.", HKS_VM_AUX_FILE, 142);
    }
    b->p += n;
}

/* Lua's luaL_pushresult: the text flushed and its pieces joined */
inline void luaL_pushresult(luaL_Buffer *b)
{
    FUN_00ddb460(b);
    FUN_00d94bc0(b->L, b->lvl);
}

/* hksi_lua_insert (the name from its assertion message), inlined: the
 * stack's top value moved down to an index, the ones from there up moved
 * up one: the frame's size read once, the index made an offset back from
 * the top (a positive index as size + (1 - index), tested `index > 0`:
 * FUN_00dd30b0 computes `1 - index`, adds the size and takes it with
 * `cmovg`; a negative one negated: `lea eax, [rcx+1]` tested against the
 * size in FUN_00decd20), the moves counted up from 1 to it (`dec; jne` on
 * the offset less one, FUN_00de7e90, FUN_00decd20), the slot reached back
 * from the top (each move addressed from the top by the count: the
 * preheader sets the count before the moving slot, 0xde3970,
 * FUN_00de3860); a positive index's offset is the frame's slots as the
 * pointer difference (64 bits) with 1 - index added, converted to int in
 * its own branch: the base adds 0xffffffff to the shifted difference
 * (`mov ebx, 0xffffffff`, `lea rcx, [rdx+rbx]` at 0xde391f/0xde394d) and
 * keeps both bound tests (0xde3951, 0xde3959); the top
 * read once and stored back after the moves (`mov [rbx+0x48], rax` in
 * FUN_00dbe6c0 and FUN_00deb320; FUN_00dee5d0: `shl 0x1c; sar 0x1c; neg`
 * for the slot); the state's check is the
 * insert's own (0x3238a, line 898, between the remove's 874 and the
 * index's 912): the base keeps it at one site only (0xdd3370,
 * hksi_luaL_addvalue: the state loaded in the block of the test) */
inline void hksi_lua_insert(lua_State *s, int index)
{
    if (!(s != 0)) {
        hksAssertFailed(0x3238a, "s != NULL", "hksi_lua_insert",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 898);
    }
    const int size = argumentCount(s);
    int offset;
    if (index > 0)
        offset = s->top - s->base + (1 - index);
    else
        offset = -index;
    if (!(offset > 0 && offset <= size)) {
        hksAssertFailed(0x211fff22, "offset > 0 && offset <= hks::S_API_STACK_FRAMESIZE(s)",
                        "hksi_lua_insert", "Parameter 'index' is invalid", HKS_LUA_IMPL_FILE, 912);
    }
    HksObject *top = s->top;
    const HksObject value = top[-1];
    for (int i = 1; i < offset; ++i)
        HKS_SET_OBJECT(top - i, top - i - 1);
    *(top - offset) = value;
    s->top = top;
}

/* derived names: the depth of the running call and the slot that holds
 * the base of the call at a depth (the state's own for the running call,
 * else kept in the next call's record) */
inline int callDepth(lua_State *s)
{
    return s->callInfo - s->callInfos;
}

inline HksObject **frameBaseSlot(lua_State *s, int level)
{
    return level == callDepth(s) ? &s->base : &s->callInfos[level + 1].base;
}

/* derived name: Lua's findlocal (FUN_00ddb700): the name of a call's n-th
 * local variable, "(*temporary)" for a slot of its frame without one, else
 * null; it reads and writes nothing else */
const char *FUN_00ddb700(lua_State *s, const lua_Debug *ar, int n);

/* derived name: Lua's lua_objlen by its arguments: the length of a value
 * (FUN_00d96ff0) */
size_t FUN_00d96ff0(lua_State *state, const HksObject *value);

/* The pseudo-indices (Lua 5.1's, by the values the bytes compare with) */
#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)
#define lua_upvalueindex(i) (LUA_GLOBALSINDEX - (i))

/* indexToHksObjectSafe (the name from its assertion message), inlined:
 * whether an index reaches a value, and the value: an argument (from 1) or
 * one from the stack's top (from -1), null and false outside the frame;
 * the globals, the registry, the running function's environment (set in
 * the state's slot for it) or one of its upvalues for a pseudo-index; the
 * registry written before the globals (the base compares -10002 first: the
 * case written first is tested last). An argument's slot is tested for the
 * result and again for the value (`setae al`, then `cmovb rsi, rcx` at
 * 0xdd376e; `setae sil` at 0xdee1fc, then `cmp rcx, rax; cmovb rsi, rcx` at
 * 0xdee21b) */
inline int indexToHksObjectSafe(lua_State *s, int index, HksObject **object)
{
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0) {
            HksObject *value = s->base + index - 1;
            const int outside = value >= s->top;
            *object = value < s->top ? value : 0;
            return outside;
        }
        if (index < 0) {
            HksObject *value = s->top + index;
            const int outside = !(value >= s->base);
            *object = outside ? 0 : value;
            return outside;
        }
        *object = 0;
        return 1;
    }
    if (index == LUA_REGISTRYINDEX) {
        *object = &s->global->registry;
    } else if (index == LUA_GLOBALSINDEX) {
        *object = &s->globalTable;
    } else {
        /* the running function, below the frame's base */
        HksObject *base = s->base;
        if (index == LUA_ENVIRONINDEX) {
            if (!(base > s->stack)) {
                hksAssertFailed(0x47daca3b, "S_API_STACK_BASE(s) > S_API_STACK_BOTTOM(s)",
                                "indexToHksObjectSafe", "No context for LUA_ENVIRONINDEX",
                                HKS_LUA_IMPL_FILE, 87);
            }
            s->environment.value.pointer =
                static_cast<HksCClosure *>(base[-1].value.pointer)->environment;
            s->environment.type = 5;
            *object = &s->environment;
        } else {
            *object = static_cast<HksCClosure *>(base[-1].value.pointer)->upvalues +
                      (LUA_GLOBALSINDEX - index - 1);
        }
    }
    return 0;
}

/* hksi_lua_objlen (the name from its assertion message), inlined: the
 * length of the value at an index (FUN_00d96ff0), 0 outside the frame */
inline size_t hksi_lua_objlen(lua_State *s, int index)
{
    if (!(s != 0)) {
        hksAssertFailed(0xa00f238a, "s != NULL", "hksi_lua_objlen",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1398);
    }
    HksObject *value;
    return indexToHksObjectSafe(s, index, &value) ? 0 : FUN_00d96ff0(s, value);
}

/* derived name: indexToHksObjectSafe without its assertion, as the game's
 * own script functions resolve an index (FUN_00e81bd0: the environment's
 * pseudo-index reads the running function below the frame's base with no
 * test of the stack's bottom), the registry tested before the globals as
 * in indexToHksObjectFast (the base compares -10002 first: the case
 * written first is tested last) */
inline int indexToHksObjectUnchecked(lua_State *s, int index, HksObject **object)
{
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0) {
            HksObject *value = s->base + index - 1;
            const int outside = !(value < s->top);
            *object = outside ? 0 : value;
            return outside;
        }
        if (index < 0) {
            HksObject *value = s->top + index;
            const int outside = !(value >= s->base);
            *object = outside ? 0 : value;
            return outside;
        }
        *object = 0;
        return 1;
    }
    if (index == LUA_REGISTRYINDEX) {
        *object = &s->global->registry;
    } else if (index == LUA_GLOBALSINDEX) {
        *object = &s->globalTable;
    } else {
        /* the running function, below the frame's base */
        HksObject *base = s->base;
        if (index == LUA_ENVIRONINDEX) {
            s->environment.value.pointer =
                static_cast<HksCClosure *>(base[-1].value.pointer)->environment;
            s->environment.type = 5;
            *object = &s->environment;
        } else {
            *object = static_cast<HksCClosure *>(base[-1].value.pointer)->upvalues +
                      (LUA_GLOBALSINDEX - index - 1);
        }
    }
    return 0;
}

/* derived names: Lua's lua_type, lua_tonumber, lua_tolstring (no length)
 * and lua_toboolean over indexToHksObjectUnchecked, as the game's argument
 * readers inline them, the state passed once: the call after a lookup that
 * stored the environment uses the state the lookup read (FUN_00c8d380:
 * `mov rdi, rax` before FUN_00db6f40, no second load of the reader's state) */
inline int typeAtUnchecked(lua_State *s, int index)
{
    HksObject *object;
    if (indexToHksObjectUnchecked(s, index, &object))
        return -1;
    const int type = object->type & 0xf;
    return type == 9 || type == 10 ? 6 : type;
}

inline float numberAtUnchecked(lua_State *s, int index)
{
    HksObject *object;
    if (indexToHksObjectUnchecked(s, index, &object))
        return 0.0f;
    return FUN_00db6f40(s, object);
}

inline const char *stringAtUnchecked(lua_State *s, int index)
{
    HksObject *object;
    if (indexToHksObjectUnchecked(s, index, &object))
        return 0;
    return FUN_00db6b20(s, object, 0);
}

/* an int as Lua's lua_toboolean returns it: the failure's 0 and the
 * value's 1 or 0 join as ints (FUN_00c8c570: `xor esi, esi` to the store,
 * `movzx esi, cl` before it) */
inline int booleanAtUnchecked(lua_State *s, int index)
{
    HksObject *object;
    if (indexToHksObjectUnchecked(s, index, &object))
        return 0;
    const int type = object->type & 0xf;
    return type != 0 && (type != 1 || object->value.boolean != 0);
}

/* indexToHksObjectFast (the name from its assertion message), inlined:
 * the value an index reaches, unchecked: an argument (from 1) or one from
 * the stack's top (0 and below); the globals, the registry, the running
 * function's environment (set in the state's slot for it) or one of its
 * upvalues for a pseudo-index */
inline HksObject *indexToHksObjectFast(lua_State *s, int index)
{
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0)
            return s->base + index - 1;
        return s->top + index;
    }
    if (index == LUA_REGISTRYINDEX)
        return &s->global->registry;
    if (index == LUA_GLOBALSINDEX)
        return &s->globalTable;
    /* the running function, below the frame's base */
    HksObject *base = s->base;
    if (index == LUA_ENVIRONINDEX) {
        if (!(base > s->stack)) {
            hksAssertFailed(0x47daca3a, "S_API_STACK_BASE(s) > S_API_STACK_BOTTOM(s)",
                            "indexToHksObjectFast", "No context for LUA_ENVIRONINDEX",
                            HKS_LUA_IMPL_FILE, 125);
        }
        s->environment.value.pointer =
            static_cast<HksCClosure *>(base[-1].value.pointer)->environment;
        s->environment.type = 5;
        return &s->environment;
    }
    return static_cast<HksCClosure *>(base[-1].value.pointer)->upvalues +
           (LUA_GLOBALSINDEX - index - 1);
}

/* hksi_lua_pushvalue (the name from its assertion message), inlined: a
 * copy of the value at an index pushed */
inline void hksi_lua_pushvalue(lua_State *s, int index)
{
    if (!(s != 0)) {
        hksAssertFailed(0x1238a, "s != NULL", "hksi_lua_pushvalue",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 837);
    }
    const HksObject *value = indexToHksObjectFast(s, index);
    HksObject *top = s->top;
    HKS_SET_OBJECT(top, value);
    s->top = top + 1;
}

/* derived name: Lua's lua_rawgeti by its arguments: the value of a table
 * (or a structure) under an integer key written to `value`, timed as an
 * API call (FUN_00db8860, its body not written) */
void FUN_00db8860(lua_State *state, const HksObject *table, int n, HksObject *value);

/* hksi_lua_rawgeti (the name from its assertion message), inlined: the
 * value under the integer key n of the table at an index pushed */
inline void hksi_lua_rawgeti(lua_State *s, int index, int n)
{
    if (!(s != 0)) {
        hksAssertFailed(0x600f238a, "s != NULL", "hksi_lua_rawgeti",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1291);
    }
    const HksObject *table = indexToHksObjectFast(s, index);
    HksObject *top = s->top;
    FUN_00db8860(s, table, n, top);
    s->top = top + 1;
}

/* derived name: Lua's lua_rawseti by its arguments: a table's (or a
 * structure's) value under an integer key set (FUN_00db8c70, its body not
 * written) */
void FUN_00db8c70(lua_State *state, const HksObject *table, int n, HksObject *value);

/* hksi_lua_rawseti (the name from its assertion message), inlined: the
 * stack's top value stored under the integer key n of the table at an
 * index, then popped */
inline void hksi_lua_rawseti(lua_State *s, int index, int n)
{
    if (!(s != 0)) {
        hksAssertFailed(0x800f238a, "s != NULL", "hksi_lua_rawseti",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1326);
    }
    const HksObject *table = indexToHksObjectFast(s, index);
    FUN_00db8c70(s, table, n, s->top - 1);
    --s->top;
}

/* hksi_luaL_checkstack (the name from its assertion message), inlined:
 * room made for sz more values (the message is not used) */
inline void hksi_luaL_checkstack(lua_State *s, int sz, const char *msg)
{
    if (!(s != 0)) {
        hksAssertFailed(0x1f99d4a2, "s != NULL", "hksi_luaL_checkstack",
                        "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 389);
    }
    hksi_lua_checkstack(s, sz);
}

/* Lua's lua_tolstring, inlined: the string at an index and its length,
 * null (the length untouched) when the index reaches no value */
inline const char *toLString(lua_State *s, int index, size_t *length) /* derived name */
{
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value))
        return 0;
    return FUN_00db6b20(s, value, length);
}

/* hks_obj_rawset (the name from its assertion message; leaf_00db8af0.cpp) */
void FUN_00db8af0(lua_State *state, const HksObject *tbl, const HksObject *key,
                  const HksObject *value);

/* hksi_lua_rawset (the name from its assertion message), inlined (its
 * out-of-line copy FUN_013bd9a0): the table at an index gets, raw, the
 * value on the stack's top under the key below it, and both are popped */
inline void hksi_lua_rawset(lua_State *s, int index)
{
    if (!(s != 0)) {
        hksAssertFailed(0x700f238a, "s != NULL", "hksi_lua_rawset",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1308);
    }
    const HksObject *table = indexToHksObjectFast(s, index);
    HksObject *top = s->top;
    FUN_00db8af0(s, table, top - 2, top - 1);
    s->top -= 2;
}

/* derived name: Lua's lua_replace without its check: the stack's top
 * value moved to an index below the top (negative), the top popped */
inline void replaceTop(lua_State *state, int index)
{
    HksObject *top = state->top;
    HKS_SET_OBJECT(&top[index], &top[-1]);
    state->top = top - 1;
}

/* Lua's lua_isnumber and lua_tonumber, inlined: whether the value at an
 * index holds a number (nil read as none before the call), and its number,
 * 0 when the index reaches nothing. derived names. */
inline int isNumberAt(lua_State *s, int index)
{
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value))
        return 0;
    if ((value->type & 0xf) == 0)
        return 0;
    return FUN_00db70c0(s, value);
}

inline float numberAt(lua_State *s, int index)
{
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value))
        return 0;
    return FUN_00db6f40(s, value);
}

/* derived name: Lua's lua_pushlightuserdata: a light userdata (tag 2) pushed */
inline void pushLightUserdata(lua_State *state, void *pointer)
{
    HksObject *top = state->top;
    top->value.pointer = pointer;
    top->type = 2;
    state->top = top + 1;
}

/* hksi_lua_rawget (the name from its assertion message), inlined: the
 * stack's top key replaced by the value of the table at an index under it */
inline void hksi_lua_rawget(lua_State *s, int index)
{
    if (!(s != 0)) {
        hksAssertFailed(0x500f238a, "s != NULL", "hksi_lua_rawget",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1276);
    }
    const HksObject *table = indexToHksObjectFast(s, index);
    HksObject *key = s->top - 1;
    FUN_00db8650(s, table, key, key);
}

/* hks_obj_next (the name from its assertion messages; leaf_00db9700.cpp) */
void FUN_00db9700(lua_State *state, const HksObject *tbl, HksObject *key, HksObject *value);

/* hksi_lua_next (the name from its assertion message), inlined: the entry
 * after the key on the stack's top of the table at an index, the key
 * replaced by the next one and its value pushed (1); past the last entry
 * the key and the value popped (0) through hksi_lua_pop, whose state test
 * stays until the link inlines its report: a caller's own block for the
 * pop (FUN_00dbc000's `test byte [r12+0x10], 0xf; jne` and stores after
 * it), where leaf_013bcf40.cpp's copy, left alone, has its pop speculated
 * into a `cmove` */
inline int hksi_lua_next(lua_State *s, int index)
{
    if (!(s != 0)) {
        hksAssertFailed(0x800f238a, "s != NULL", "hksi_lua_next",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1373);
    }
    const HksObject *table = indexToHksObjectFast(s, index);
    HksObject *top = s->top;
    HksObject *key = top - 1;
    FUN_00db9700(s, table, key, top);
    s->top = top + 1;
    if ((key->type & 0xf) == 0) {
        hksi_lua_pop(s, 2);
        return 0;
    }
    return 1;
}

/* derived name: Lua's lua_topointer over the value at an index, read with
 * no test when the index reaches nothing (the value made null) */
inline void *toPointer(lua_State *s, int index)
{
    HksObject *value;
    indexToHksObjectSafe(s, index, &value);
    switch (value->type & 0xf) {
    case 5:
    case 8:
    case 9:
    case 10:
    case 12:
        return value->value.pointer;
    case 2:
        return value->value.pointer;
    case 7:
        return static_cast<HksUserdata *>(value->value.pointer) + 1;
    default:
        return 0;
    }
}

/* hksi_lua_settable (the name from its assertion message), inlined: the
 * table at an index given the stack's top value under the key below it,
 * both popped */
inline void hksi_lua_settable(lua_State *s, int index)
{
    if (!(s != 0)) {
        hksAssertFailed(0x400f238a, "s != NULL", "hksi_lua_settable",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1258);
    }
    HksObject *table = indexToHksObjectFast(s, index);
    HksObject *top = s->top;
    FUN_00db84e0(s, table, top - 2, top - 1);
    s->top -= 2;
}

/* derived names: the io library's file as its userdata holds it (a pointer
 * to this record, whose first word is the C stream: FUN_00de80e0 flushes
 * it), and Lua's getiofile: the library's default file in a slot of its
 * environment (1 input, 2 output) pushed and read back from the stack's top
 * as a userdata (a light one as it is, a full one's value past its block),
 * the value at the top made null outside the frame and read with no test */
struct HksIoFile {
    FILE *file;
};

inline void *userdataOf(const HksObject *value) /* derived name */
{
    const int type = value->type & 0xf;
    if (type == 7)
        return static_cast<HksUserdata *>(value->value.pointer) + 1;
    if (type == 2)
        return value->value.pointer;
    return 0;
}

inline HksIoFile *getIoFile(lua_State *s, int slot) /* derived name */
{
    hksi_lua_rawgeti(s, LUA_ENVIRONINDEX, slot);
    HksObject *object;
    indexToHksObjectSafe(s, -1, &object);
    return *static_cast<HksIoFile **>(userdataOf(object));
}

/* derived name: Lua's lua_touserdata: the userdata at an index (userdataOf),
 * null when the index reaches nothing */
inline void *toUserdataAt(lua_State *s, int index)
{
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value))
        return 0;
    return userdataOf(value);
}

/* derived names: the head every collected object starts with, its low bit
 * the collector's mark, and the marking of a value's object (FUN_00dc6090,
 * its body not written) */
struct HksGcObject {
    u64 flags;
};

void FUN_00dc6090(HksCollector *collector, const HksObject *value);

/* derived name: the collector's barrier as a call (leaf_00db9c70.cpp) */
void FUN_00db9c70(lua_State *s, HksGcObject *parent, const HksObject *value);

/* hksi_lua_replace (the name from its assertion message), inlined: the
 * stack's top value moved to an index (indexToHksObjectFast: no test of
 * the frame, FUN_00def690), the running function's object barriered for an
 * upvalue's, the top popped */
inline void hksi_lua_replace(lua_State *s, int index)
{
    if (!(s != 0)) {
        hksAssertFailed(0x4238a, "s != NULL", "hksi_lua_replace",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 949);
    }
    HksObject *value = s->top - 1;
    HksObject *object = indexToHksObjectFast(s, index);
    HKS_SET_OBJECT(object, value);
    if (index < LUA_GLOBALSINDEX)
        FUN_00db9c70(s, static_cast<HksGcObject *>(s->base[-1].value.pointer), value);
    s->top = value;
}

/* derived name: the collector's barrier, inlined (FUN_00db9c70 times it as
 * a call; FUN_00db6800): while it marks, a value stored in a marked object
 * has its own object marked (a string only marked, a fixed string, its
 * length's top bit set, left alone); the value's tag is read once the
 * collector is found marking (FUN_00db5d80 reads it at 0xdb5fe3, after the
 * test, through the popped slot's address kept for the top's store) */
inline void gcBarrier(HksGlobal *global, HksGcObject *parent, const HksObject *value)
{
    if (global->collector.gcState == 1) {
        const int type = value->type & 0xf;
        switch (type) {
        case 4: /* a string, table, function, userdata, thread or structure */
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 12:
            break;
        default:
            return;
        }
        if (parent->flags & 1) {
            if (type == 4 &&
                static_cast<s64>(static_cast<HksString *>(value->value.pointer)->lengthAndFlags) <
                    0)
                return;
            HksGcObject *object = static_cast<HksGcObject *>(value->value.pointer);
            if (!(object->flags & 1)) {
                object->flags |= 1;
                if (type != 4)
                    FUN_00dc6090(&global->collector, value);
            }
        }
    }
}

/* derived name: the same by the state */
inline void gcBarrier(lua_State *s, HksGcObject *parent, const HksObject *value)
{
    gcBarrier(s->global, parent, value);
}

/* derived name: the tag of the value at an index (its low four bits), -1
 * (none) outside the frame */
inline int typeAt(lua_State *s, int index) /* derived name */
{
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value))
        return -1;
    return value->type & 0xf;
}

/* hksi_lua_getmetatable (the name from its assertion message; its home
 * lua_impl.inl), inlined (hksi_hks_error, 0xdb3dc7): the metatable of the
 * value at an index pushed (1), else nothing pushed (0, also when the
 * index reaches no value); the out-of-line copy is FUN_013bd4e0 */
inline int hksi_lua_getmetatable(lua_State *s, int index)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x100f238a, "s != NULL", "hksi_lua_getmetatable",
               "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1192);
        __builtin_trap();
    }
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value))
        return 0;
    HksObject *top = s->top;
    if (!FUN_00d96dd0(s, value, top))
        return 0;
    s->top = top + 1;
    return 1;
}

/* hksi_lua_type by its arguments (Lua's lua_type; the name from an
 * assertion's text: FUN_00db6800), inlined: the type at an index, the two
 * kinds of function (9, 10) read as 6 before the outside case's -1 joins
 * it (FUN_00deff10: the -1 threaded straight to its caller's last test) */
inline int hksi_lua_type(lua_State *s, int index)
{
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value))
        return -1;
    const int type = value->type & 0xf;
    return type == 9 || type == 10 ? 6 : type;
}

/* derived name: the check of the library's public API layer (Lua's
 * luaL_checktype for a table), over the same test as hksi_hksL_checktable
 * with the same reports, the type read by hksi_lua_type at any index (the
 * stack's top read for -1 at FUN_00de9ef0, 0xde9f1c) and the state's report
 * made through the VM's reporter as the API layer's other inlines make it.
 * The base has both forms of the test: this one where its two tests reach
 * the link apart (`test dil, sil; jne` then `and cl, sil; jne`, 0xdee2cb;
 * the link's last CFGSimplification merges them with no InstCombine after
 * it), hksi_hksL_checktable's where the unit stage merged and factored them
 * (`or`, then one test of 9 and 10: FUN_00dee3a0, FUN_00ddf100,
 * FUN_00ddedd0) */
inline void hksL_checktable(lua_State *s, int argument)
{
    if (!(s != 0)) {
        hksAssertFailed(0x1f0924a2, "s != NULL", "hksi_hksL_checktable",
                        "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 423);
    }
    if (hksi_lua_type(s, argument) != 5 && hksi_lua_type(s, argument) != 12)
        FUN_00dd38c0(s, argument, "table/struct");
}

/* derived name: Lua's lua_pushthread: the state pushed as a thread (tag 8;
 * FUN_00def690, FUN_00def9b0) */
inline void pushThread(lua_State *state)
{
    HksObject *top = state->top;
    top->value.pointer = state;
    top->type = 8;
    state->top = top + 1;
}

/* derived name: the environment of a value copied to a slot
 * (leaf_00db7b30.cpp) */
void FUN_00db7b30(lua_State *state, const HksObject *object, HksObject *environment);

/* hksi_lua_getfenv (the name from its assertion message), inlined: the
 * environment of the value at an index pushed, nil outside the frame */
inline void hksi_lua_getfenv(lua_State *s, int index)
{
    if (!(s != 0)) {
        hksAssertFailed(0x8238a, "s != NULL", "hksi_lua_getfenv",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1060);
    }
    HksObject *top = s->top;
    HksObject *object;
    if (indexToHksObjectSafe(s, index, &object))
        top->type = 0;
    else
        FUN_00db7b30(s, object, top);
    s->top = top + 1;
}

/* Lua's lua_isnoneornil, as a macro over lua_isnone and lua_isnil: the
 * type read twice (the base stores the environment's slot once for each) */
#define lua_isnoneornil(s, n) (typeAt(s, n) == -1 || typeAt(s, n) == 0)

/* derived name: Lua's lua_setmetatable by its arguments, an object's
 * metatable set to a table (leaf_00d971b0.cpp); returns 0 (the base's
 * `xor eax, eax` before its ret; no caller reads it) */
int FUN_00d971b0(lua_State *state, const HksObject *object, const HksObject *metatable);

/* hksi_lua_setmetatable (the name from its assertion message; its home
 * lua_impl.inl, out of line at FUN_00ddb270), inlined: the value at an index
 * given the stack's top value as its metatable, which is popped; nothing
 * done when the index reaches no value */
inline void hksi_lua_setmetatable(lua_State *s, int index)
{
    if (!(s != 0)) {
        hksAssertFailed(0x200f238a, "s != NULL", "hksi_lua_setmetatable",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1216);
    }
    HksObject *object;
    if (indexToHksObjectSafe(s, index, &object))
        return;
    FUN_00d971b0(s, object, s->top - 1);
    --s->top;
}

/* derived name: Lua's lua_pop */
inline void pop(lua_State *state, int count)
{
    state->top -= count;
}

/* derived names: the base library's load's state for its reader: the
 * registry references of the slot that keeps the last piece read and of
 * the reader function (FUN_00deff10 and load, FUN_00dee8f0) */
struct LoadReaderRefs {
    int pieceRef;
    int functionRef;
};

/* derived name: Lua's lua_Reader: the loader calls it through the pointer
 * for the next piece of a chunk with the data its caller gave (the base
 * library's load passes FUN_00deff10 with its LoadReaderRefs, the buffer
 * loaders FUN_00dde6d0 with their buffer) */
typedef const char *(*lua_Reader)(lua_State *s, void *data, size_t *size);

/* derived names: Lua's LoadS, the record a buffer loader hands its reader
 * (FUN_00dde6d0, "bufferReader"): the text and the bytes not yet answered
 * (FUN_00dd4dd0 builds it on its frame) */
struct HksBuffer /* derived name */
{
    const char *string; /* +0x0 */
    size_t size;        /* +0x8 */
};

/* derived names: Lua's lua_load under the compiler's settings: a chunk
 * compiled from the pieces the reader answers, named by the chunk name */
int FUN_00dcdf60(lua_State *s, HksGlobal::HksCompilerSettings *settings, lua_Reader reader,
                 void *data, const char *chunkname);

/* derived name: Lua's generic_reader (lbaselib's load): the next piece of a
 * chunk from the reader function (leaf_00deff10.cpp); the data is the load's
 * LoadReaderRefs */
const char *FUN_00deff10(lua_State *s, void *data, size_t *size);

/* hksi_lua_getallocf (the name from its assertion message, vm-core.cpp line
 * 1513), inlined: the VM's allocation function, its user data through `user`
 * (FUN_00dd2650) */
inline void *(*hksi_lua_getallocf(lua_State *s, void **user))(void *, void *, size_t, size_t)
{
    if (!(s != 0)) {
        hksAssertFailed(0xf201a986, "s != NULL", "hksi_lua_getallocf",
                        "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1513);
    }
    if (user)
        *user = s->global->allocateUser;
    return s->global->allocate;
}

#endif
