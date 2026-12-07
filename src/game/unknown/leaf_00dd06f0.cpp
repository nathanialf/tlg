/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_profiler.h"

/* derived names: the VM's table of strings (HksGlobal's at +0x1a8) as the
 * function reads it: the slots, a power of two of them, at +0x0, the count
 * of strings at +0x8 and the mask of the slots at +0xc */
struct StringTable00dd06f0 { /* derived name */
    HksString **slots;       /* +0x0 */
    int count;               /* +0x8 */
    u32 mask;                /* +0xc */
};

/* derived names: the global state as its memory manager (leaf_00dc6090.cpp's
 * HksMemory00dc6090): the bytes allocated at +0x18, their peak at +0x20, a
 * thread at +0x50 whose global's profiler is told of each block, the
 * collector's phase at +0xb8 and, at +0x18c, how many slots of the old table
 * the collector's sweep has passed */
struct HksMemory00dd06f0 { /* derived name */
    void *(*allocate)(void *user, void *block, size_t oldSize, size_t newSize);
    void *user;
    u8 unknown10[0x8];
    size_t used; /* +0x18 */
    size_t peak; /* +0x20 */
    u8 unknown28[0x28];
    lua_State *state; /* +0x50 */
    u8 unknown58[0xb8 - 0x58];
    int gcState; /* +0xb8 */
    u8 unknownbc[0x18c - 0xbc];
    u32 sweptSlots; /* +0x18c */
};

void FUN_00dcb060(Writer00dcaee0 *writer, u64 first, int kind, u64 second);
void FUN_00dcaee0(Writer00dcaee0 *writer, u64 first, int kind, u64 second);
void *FUN_013bd0a0(lua_State *state, size_t size, int kind);

/* externalAllocate (the name from its assertion message, MemoryManager.h of
 * the VM, line 59) */
static inline void *externalAllocate(HksMemory00dd06f0 *memory, void *block, size_t oldSize,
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

/* derived name: a block of a kind from the memory manager: the profiler
 * told, the bytes counted and their peak kept */
static inline void *allocateBlock(HksMemory00dd06f0 *memory, size_t size, int kind)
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

/* derived name: a block given back to the memory manager */
static inline void freeBlock(HksMemory00dd06f0 *memory, void *block, size_t size, int kind)
{
    if (memory->state)
        if (Writer00dcaee0 *profiler = memory->state->global->profiler)
            FUN_00dcaee0(profiler, reinterpret_cast<u64>(block), kind, size);
    memory->used -= size;
    externalAllocate(memory, block, size, 0);
}

/* derived names: whether a string is fixed (the length word's top bit) */
static inline bool isFixed(const HksString *string)
{
    return static_cast<s64>(string->lengthAndFlags) < 0;
}

/* derived name: a string put in the first free slot from its hash */
static inline void insert(StringTable00dd06f0 *table, HksString *string)
{
    u32 index = string->hash;
    while (table->slots[index & table->mask])
        index++;
    table->slots[index & table->mask] = string;
}

/* derived name: whether a string holds the text's bytes */
static inline bool sameText(const HksString *string, const char *text, size_t length)
{
    for (size_t i = 0; i < length; i++) {
        if (text[i] != string->data[i])
            return false;
    }
    return true;
}

/* derived name: the string of the text in the slots, null when there is
 * none; a string found while the collector sweeps (phases 2 to 4) is
 * marked live unless fixed */
static inline HksString *find(lua_State *state, HksString **slots, u32 mask, const char *text,
                              size_t length, u32 hash)
{
    for (u32 index = hash;; index++) {
        HksString *string = slots[index & mask];
        if (!string)
            return 0;
        if (string->hash == hash && string->length() == length && sameText(string, text, length)) {
            if (!isFixed(string)) {
                int phase = state->global->gcState;
                if (phase >= 2 && phase <= 4)
                    string->unknown0[0] |= 1;
            }
            return string;
        }
    }
}

/* FUN_00dd06f0: the string of a text in the VM's table of strings: found
 * by hash, length and bytes (and marked live while the collector sweeps,
 * phases 2 to 4, unless fixed); else the table doubled when it would be
 * more than half full (the new slots zeroed, the old table's swept slots
 * marked, the strings put back, the old slots freed: kind 0x1d) and the
 * string made from the text unless one is given, counted and put in.
 * derived name */
// NONMATCHING: 893 bytes for 877, 244 instructions for 239 (two compiles, single unit): every block's
// operations are the base's (an operand-shape diff with registers masked leaves only these): the
// found string's block, which the base lays out after the two probe loops with `test rax, rax; jne`
// left on the unmarked way (JumpThreading threaded only the marking way), is threaded on both ways
// and laid out last here; the spills follow (0x58 bytes of frame for 0x48: the made string in r13 and
// the text in r12 where the base keeps the made string in r12 and spills the text). The third
// argument is a string (`mov r12, rdx`, read at +0x10 and returned when set): tlg_hks.h declares it
// `int`, so this definition is a second signature until that header (516 units) takes the pointer,
// and no caller's call links to this body yet.
HksString *FUN_00dd06f0(HksGlobal::HksStringTable *strings, lua_State *state, HksString *made,
                        const char *text, size_t length, u32 hash)
{
    StringTable00dd06f0 *table = reinterpret_cast<StringTable00dd06f0 *>(strings);
    u32 mask = table->mask;
    HksString **slots = table->slots;
    if (HksString *string = find(state, slots, mask, text, length, hash))
        return string;

    u32 size = mask + 1;
    if (table->count + 1 > size >> 1) {
        HksMemory00dd06f0 *memory = reinterpret_cast<HksMemory00dd06f0 *>(state->global);
        u32 newSize = size * 2;
        size_t bytes = newSize * sizeof(HksString *);
        HksString **newSlots = static_cast<HksString **>(allocateBlock(memory, bytes, 0x1d));
        table->slots = newSlots;
        memset(newSlots, 0, bytes);
        table->mask = newSize - 1;
        for (u32 i = 0; i < reinterpret_cast<HksMemory00dd06f0 *>(state->global)->sweptSlots; i++) {
            HksString *string = slots[i];
            if (string && !isFixed(string))
                string->unknown0[0] |= 1;
        }
        reinterpret_cast<HksMemory00dd06f0 *>(state->global)->sweptSlots = 0;
        for (u32 i = 0; i < size; i++) {
            if (HksString *string = slots[i])
                insert(table, string);
        }
        freeBlock(reinterpret_cast<HksMemory00dd06f0 *>(state->global), slots,
                  size * sizeof(HksString *), 0x1d);
    }

    if (!made) {
        made = static_cast<HksString *>(FUN_013bd0a0(state, length + 0x1b, 0x1c));
        made->lengthAndFlags = length;
        made->hash = hash;
        memcpy(made->data, text, length);
        made->data[length] = 0;
    }
    table->count++;
    insert(table, made);
    return made;
}
