/* src/include/tlg_game_machine005888f0.h: the object the 'XAIT' owners of
 * tlg_device_thunk.h hold at +0x1b0 (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_MACHINE005888F0_H
#define TLG_GAME_MACHINE005888F0_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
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

/* derived names: an entry of the stack at +0x288 (16 bytes: the array's
 * step is capped at 0x40000, FUN_005888f0's 0x588c24) */
struct Entry005888f0 {
    int kind;      /* +0x0: 1 and 6 read and written by FUN_005888f0 */
    void *pointer; /* +0x8 */
};

/* derived names: a mode and the slot it was given */
struct ModeSlot005888f0 {
    int mode;           /* +0x0 */
    Slot005888f0 *slot; /* +0x8 */
};

/* derived names: an entry of the array at +0x390: eight bytes not traced
 * and a counted reference. 16 bytes. */
struct Entry585cb0 { /* derived name */
    u8 unknown0[8];
    Ref00503fb0<Object016b9108> reference; /* +0x8 */
};

struct Events0057ff30; /* derived name: the list at +0x380 (leaf_0057ff30.cpp) */

struct Machine005888f0 { /* derived name */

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
        if (mode != 1 && mode != 3 && this->mode != 1 && this->mode != 3)
            return;
        Slot005888f0 *first = 0;
        Slot005888f0 *second = 0;
        Slot005888f0 *third = 0;
        Slot005888f0 *last = 0;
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
        modes[0].mode = mode;
        modes[0].slot = dropped ? 0 : first;
        modes[1].mode = mode;
        modes[1].slot = dropped ? 0 : second;
        modes[2].mode = mode;
        modes[2].slot = dropped && mode != 1 ? 0 : third;
        current = last;
        this->mode = mode;
    }

    unsigned flags; /* +0x0: bit 0 tested by setMode */
    u8 unknown4[0xbc];
    Slot005888f0 slotsC0[4]; /* +0xc0: modes 1, 2, 6 and 7 */
    u8 unknown120[0x18];
    Slot005888f0 slots138[4]; /* +0x138: modes 1, 2, 6 and 7 */
    u8 unknown198[0x30];
    u8 unknown1c8[0xa8];                /* +0x1c8: the pointer FUN_005888f0 pushes with kind 6 */
    Slot005888f0 slot270;               /* +0x270: mode 1's */
    Array05943280<Entry005888f0> stack; /* +0x288 */
    u8 unknown2a0[0x18];
    Slot005888f0 slots2b8[4];  /* +0x2b8: modes 1, 2, 6 and 7 */
    Slot005888f0 *current;     /* +0x318 */
    int mode;                  /* +0x320 */
    ModeSlot005888f0 modes[3]; /* +0x328 */
    u8 unknown358[0x28];
    Events0057ff30 *events; /* +0x380 */
    u8 unknown388[0x8];
    Array05943280<Entry585cb0> entries; /* +0x390 */
    u8 unknown3a8[0xd8];
    Array05943280<Name> names; /* +0x480 */
};

static_assert(__builtin_offsetof(Machine005888f0, stack) == 0x288, "Machine005888f0: +0x288");
static_assert(__builtin_offsetof(Machine005888f0, mode) == 0x320, "Machine005888f0: +0x320");
static_assert(__builtin_offsetof(Machine005888f0, modes) == 0x328, "Machine005888f0: +0x328");
static_assert(__builtin_offsetof(Machine005888f0, events) == 0x380, "Machine005888f0: +0x380");
static_assert(__builtin_offsetof(Machine005888f0, entries) == 0x390, "Machine005888f0: +0x390");
static_assert(__builtin_offsetof(Machine005888f0, names) == 0x480, "Machine005888f0: +0x480");

#endif
