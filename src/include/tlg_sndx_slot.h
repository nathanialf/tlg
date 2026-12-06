/* src/include/tlg_sndx_slot.h: a slot of the sound runtime's pools (game
 * region, the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_SNDX_SLOT_H
#define TLG_SNDX_SLOT_H

#include "tlg_types.h"

/* derived names: a pool of slots and a slot taken from it: the pool counts
 * the slots in use (+0x54) and marks each in a bit set (+0x58); what takes a
 * slot holds the pool, the slot's index and a block of memory (a stream's
 * ring of blocks is an array of them, FUN_00f00600 gives each back), 40
 * bytes in all. The pool's first 0x50 bytes are not traced. */
struct SlotBits00f004c0 { /* derived name */

    bool test(unsigned index) const
    {
        return (words[index >> 5] & (1 << (index & 31))) != 0;
    }

    void set(unsigned index, bool on)
    {
        words[index >> 5] =
            (words[index >> 5] & ~(1 << (index & 31))) | ((unsigned)on << (index & 31));
    }

    unsigned words[1];
};

struct SlotPool00f004c0 { /* derived name */
    u8 unknown0[0x50];
    u32 capacity;          /* +0x50 */
    s32 used;              /* +0x54 */
    SlotBits00f004c0 bits; /* +0x58: one bit for each slot in use */
};

struct Slot00f004c0 {       /* derived name */
    SlotPool00f004c0 *pool; /* +0x0 */
    u32 index;              /* +0x8 */
    u8 unknownc[0x4];
    u8 *data;      /* +0x10: a stream's block (FUN_00f00860's units) */
    u64 size;      /* +0x18 */
    u64 unknown20; /* +0x20: the size a block was opened with (FUN_00f01930) */
};

/* a slot given back to its pool (leaf_00f004c0.cpp) */
void FUN_00f004c0(Slot00f004c0 *slot); /* derived name */

#endif
