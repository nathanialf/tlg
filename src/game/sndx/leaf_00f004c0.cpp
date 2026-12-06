/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_sndx_lock.h"
#include "tlg_sndx_settings05a8e0e0.h"

/* derived names: a pool of slots and a slot taken from it: the pool counts
 * the slots in use (+0x54) and marks each in a bit set (+0x58); what takes a
 * slot holds the pool, the slot's index and 16 bytes of its own, 40 bytes in
 * all (FUN_00f00600 gives back a stream's, 40 bytes apart). The pool's first
 * 0x50 bytes and the holder's last 8 are not traced. */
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
    u64 unknown10[2]; /* +0x10 */
    u8 unknown20[0x8];
};

/* derived name: a slot given back to its pool under the runtime's lock: its
 * bit cleared, one less in use, and the holder emptied; nothing when the
 * holder has no pool, its index is past the pool's capacity or the slot is
 * not in use */
// NONMATCHING: 311 bytes for 311, every block's code equal; the lock's loop: the base holds ONE
// `lock cmpxchg dword ptr [rbx], r12d` (0xf00525: the entry jumps to it, `inc [tries]` falls into
// it) with `mov r12d, 1` before the tries' store; the build holds the rotated loop's two identical
// ones (D96's tailmerge-01 keeps them apart) and stores the tries first. Classified, a D96 question
// (the lock at +0 of its block: the guard's and the latch's exchanges are the same instruction)
void FUN_00f004c0(Slot00f004c0 *slot) /* derived name */
{
    if (!slot || !slot->pool || slot->pool->capacity <= slot->index)
        return;
    sndxSpinLock(&D_5a8e0e0->lock);
    SlotPool00f004c0 *pool = slot->pool;
    if (pool->bits.test(slot->index)) {
        pool->bits.set(slot->index, false);
        --pool->used;
        slot->pool = 0;
        slot->index = 0;
        slot->unknown10[0] = 0;
        slot->unknown10[1] = 0;
    }
    sndxSpinUnlock(&D_5a8e0e0->lock);
}
