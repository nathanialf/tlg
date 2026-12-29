/* src/include/tlg_game_machine005888f0.h: the object the 'XAIT' owners of
 * tlg_device_thunk.h hold at +0x1b0 (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_MACHINE005888F0_H
#define TLG_GAME_MACHINE005888F0_H

#include "tlg_game_array.h"
#include "tlg_game_entry00588100.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_types.h"

/* derived names: what the 'XAIT' owners hold at +0x1b0 (their builders'
 * +0x128, FUN_005888f0): a mode at +0x320 with, for each mode, a slot of
 * each of three groups and one more for mode 1, a stack of (kind, pointer)
 * pairs at +0x288, a list of events at +0x380 (FUN_0057ff30), an array of
 * entries at +0x390 (FUN_00585cb0) and one of Names at +0x480
 * (FUN_00599be0) */
struct Slot005888f0 { /* derived name: 0x18 bytes, not traced */
    u8 unknown0[0x18];
};

/* derived names: an element of the arrays of scopes at +0x2a0 and +0x2b8
 * (16 bytes: `shl rcx, 4` at 0x586fc2): 8 bytes not traced, then the
 * entries the last scope of each collects (FUN_00586470, 0x586fc6) and
 * hands to the scope before it when it is dropped (FUN_005897a0, 0x58b45f
 * to 0x58b46f) */
struct Scope005888f0 { /* derived name */
    u8 unknown0[8];
    Array05943280<Entry00588100> *entries; /* +0x8 */
};

/* derived names: an entry of the stack at +0x288 (16 bytes: the array's
 * step is capped at 0x40000, FUN_005888f0's 0x588c24) */
struct Entry005888f0 {
    int kind;      /* +0x0: 1 and 6 read and written by FUN_005888f0 */
    void *pointer; /* +0x8 */
};

/* derived names: a mode and the slot of one group it was given; the
 * groups hold different elements (FUN_005897a0 grows the first's with
 * 16-byte elements, 0x589b38, and adds to the second's through
 * FUN_0058b620, 0x58ac7d; FUN_00586470 appends entries to the third's) */
template <class T> struct ModeSlot005888f0 {
    int mode; /* +0x0 */
    T *slot;  /* +0x8 */
};

/* derived names: an entry of the table of 32 buckets FUN_0057f6b0 makes and
 * fills, 0x18 bytes: the hash (the name's index) at +0x0, the name at +0x4,
 * a 32-bit value at +0x8 (`mov [rax+8], ecx`), the next entry at +0x10 */
struct Entry0057fa50 { /* derived name */
    u32 hash;          /* +0x0 */
    Name name;         /* +0x4 */
    u32 value;         /* +0x8 */
    u8 unknownc[0x4];
    Entry0057fa50 *next; /* +0x10 */
};

/* derived names: an entry of the table of the tables made for a group's name
 * (FUN_0057f6b0: `mov qword [rax+8], r13` at 0x57f7f2) */
struct Entry0057f6b0 {                   /* derived name */
    u32 hash;                            /* +0x0 */
    Name name;                           /* +0x4 */
    NameTable<Entry0057fa50, 32> *value; /* +0x8 */
    Entry0057f6b0 *next;                 /* +0x10 */
};

class CustomAnimationClip; /* tlg_game_bhvnode.h */

struct Machine005888f0 { /* derived name */

    /* whether the current mode is 1 or 3: every setMode site tests it as
     * one masked compare (0x588b44, 0x588d76, 0x5850d6, 0x59bd2a) where
     * the mode given is two compares */
    bool inMode1Or3() const /* derived name */
    {
        return mode == 1 || mode == 3;
    }

    /* makes `mode` the current one: nothing changes when it is already, or
     * when neither it nor the current one is 1 or 3; each group's slot
     * for the mode (1, 2, 6 and 7 have one, the others none) is taken, the
     * first two dropped while bit 0 of +0x0 is set, the third kept then
     * only for mode 1 (FUN_005888f0: 0x588b33 for mode 6, 0x588d5c for the
     * mode it restores) */
    void setMode(int mode)
    {
        if (this->mode == mode)
            return;
        if (mode != 1 && mode != 3 && !inMode1Or3())
            return;
        Slot005888f0 *first = 0;
        Slot005888f0 *second = 0;
        Array05943280<Entry00588100> *third = 0;
        Array05943280<Scope005888f0> *last = 0;
        switch (mode) {
        case 1:
            first = &slot270;
            second = &slots138[0];
            third = &slotsC0[0];
            last = &slots2b8[0];
            break;
        case 2:
            second = &slots138[1];
            third = &slotsC0[1];
            last = &slots2b8[1];
            break;
        case 6:
            second = &slots138[2];
            third = &slotsC0[2];
            last = &slots2b8[2];
            break;
        case 7:
            second = &slots138[3];
            third = &slotsC0[3];
            last = &slots2b8[3];
            break;
        }
        const bool dropped = flags & 1;
        firstMode.mode = mode;
        firstMode.slot = dropped ? 0 : first;
        secondMode.mode = mode;
        secondMode.slot = dropped ? 0 : second;
        thirdMode.mode = mode;
        thirdMode.slot = dropped && mode != 1 ? 0 : third;
        current = last;
        this->mode = mode;
    }

    unsigned flags; /* +0x0: bit 0 tested by setMode */
    u8 unknown4[0xbc];
    Array05943280<Entry00588100> slotsC0[4]; /* +0xc0: modes 1, 2, 6 and 7 */
    u8 unknown120[0x18];
    Slot005888f0 slots138[4]; /* +0x138: modes 1, 2, 6 and 7 */
    u8 unknown198[0x30];
    u8 unknown1c8[0xa8];                 /* +0x1c8: the pointer FUN_005888f0 pushes with kind 6 */
    Slot005888f0 slot270;                /* +0x270: mode 1's */
    Array05943280<Entry005888f0> stack;  /* +0x288 */
    Array05943280<Scope005888f0> scopes; /* +0x2a0 */
    Array05943280<Scope005888f0> slots2b8[4];                 /* +0x2b8: modes 1, 2, 6 and 7 */
    Array05943280<Scope005888f0> *current;                    /* +0x318 */
    int mode;                                                 /* +0x320 */
    ModeSlot005888f0<Slot005888f0> firstMode;                 /* +0x328 */
    ModeSlot005888f0<Slot005888f0> secondMode;                /* +0x338 */
    ModeSlot005888f0<Array05943280<Entry00588100>> thirdMode; /* +0x348 */
    u8 unknown358[0x8];
    Array05943280<Entry00588100>
        *entries360; /* +0x360: FUN_00586470 appends to it while bit 0 of +0x0 is clear */
    u8 unknown368[0x18];
    CustomAnimationClip *clip; /* +0x380: read by FUN_0057ff30 and FUN_013cfde0 */
    u8 unknown388[0x8];
    Array05943280<Entry00588100>
        entries; /* +0x390: appended to by FUN_00586470 (0x586d6c) in mode 1 */
    u8 unknown3a8[0xd8];
    Array05943280<Name> names;           /* +0x480 */
    NameTable<Entry0057fa50, 32> values; /* +0x498: FUN_0057f6b0's without a group (0x57f830) */
    NameTable<Entry0057f6b0, 32> groups; /* +0x5b8: a table for each group (0x57f6e6) */
};

/* derived name: the object of the machine's last entry, held while it is handed over (0x58e48f to
 * 0x58e548; the same in FUN_0058e710, 0x58e755 on, and in
 * FUN_005a5080, 0x5a5139 to 0x5a51f7) */
static inline Ref00503fb0<Object016b9108> lastClip(const Machine005888f0 *machine)
{
    const unsigned count = machine->entries.size();
    return Ref00503fb0<Object016b9108>(count ? machine->entries.at(count - 1).object.get() : 0);
}

static_assert(__builtin_offsetof(Machine005888f0, stack) == 0x288, "Machine005888f0: +0x288");
static_assert(__builtin_offsetof(Machine005888f0, mode) == 0x320, "Machine005888f0: +0x320");
static_assert(__builtin_offsetof(Machine005888f0, scopes) == 0x2a0, "Machine005888f0: +0x2a0");
static_assert(__builtin_offsetof(Machine005888f0, current) == 0x318, "Machine005888f0: +0x318");
static_assert(__builtin_offsetof(Machine005888f0, firstMode) == 0x328, "Machine005888f0: +0x328");
static_assert(__builtin_offsetof(Machine005888f0, thirdMode) == 0x348, "Machine005888f0: +0x348");
static_assert(__builtin_offsetof(Machine005888f0, entries360) == 0x360, "Machine005888f0: +0x360");
static_assert(__builtin_offsetof(Machine005888f0, clip) == 0x380, "Machine005888f0: +0x380");
static_assert(__builtin_offsetof(Machine005888f0, entries) == 0x390, "Machine005888f0: +0x390");
static_assert(__builtin_offsetof(Machine005888f0, names) == 0x480, "Machine005888f0: +0x480");

#endif
