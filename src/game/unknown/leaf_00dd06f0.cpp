/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

void *FUN_013bd0a0(lua_State *s, size_t size, unsigned type);

/* derived names: whether a string is fixed (the length word's top bit) */
static inline bool isFixed(const HksString *string)
{
    return static_cast<s64>(string->lengthAndFlags) < 0;
}

/* derived name: a string put in the first free slot from its hash */
static inline void insert(HksGlobal::HksStringTable *table, HksString *string)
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
                int phase = state->global->collector.gcState;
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
// argument is a string (`mov r12, rdx`, read at +0x10 and returned when set).
HksString *FUN_00dd06f0(HksGlobal::HksStringTable *table, lua_State *state, HksString *made,
                        const char *text, size_t length, u32 hash)
{
    u32 mask = table->mask;
    HksString **slots = table->slots;
    if (HksString *string = find(state, slots, mask, text, length, hash))
        return string;

    u32 size = mask + 1;
    if (table->count + 1 > size >> 1) {
        HksGlobal *global = state->global;
        u32 newSize = size * 2;
        size_t bytes = newSize * sizeof(HksString *);
        HksString **newSlots = static_cast<HksString **>(allocateBlock(global, bytes, 0x1d));
        table->slots = newSlots;
        memset(newSlots, 0, bytes);
        table->mask = newSize - 1;
        for (u32 i = 0; i < state->global->collector.sweptSlots; i++) {
            HksString *string = slots[i];
            if (string && !isFixed(string))
                string->unknown0[0] |= 1;
        }
        state->global->collector.sweptSlots = 0;
        for (u32 i = 0; i < size; i++) {
            if (HksString *string = slots[i])
                insert(table, string);
        }
        freeBlock(state->global, slots, size * sizeof(HksString *), 0x1d);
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
