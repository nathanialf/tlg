/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_math.h"
#include "tlg_game_entry00c8b0d0.h"

/* derived names: appends an entry to the current one of two sets of 64
 * (the set's index at +0x68b4, the count at +0x68b0): the two vectors
 * copied in, the float at +0x30 set to -1 and the counted reference at
 * +0x98 emptied by compare-and-swap; returns the count after, or 0 when
 * the set is full. The 0xb0-byte entry is the one FUN_00373200 empties
 * four of (its float at +0x30, its reference at +0x98); the owner and the
 * entry's other members are not traced. */

struct Object00c8b0d0 { /* derived name */
    u8 unknown0[0x10b0];
    Entry00c8b0d0 entries[2][64]; /* +0x10b0 */
    unsigned entryCount;          /* +0x68b0 */
    unsigned current;             /* +0x68b4 */
};

unsigned FUN_00c8b0d0(Object00c8b0d0 *self, const Float4A &a, const Float4A &b) /* derived name */
{
    if (self->entryCount >= 64)
        return 0;
    const unsigned index = self->entryCount++;
    Entry00c8b0d0 &entry = self->entries[self->current][index];
    entry.unknown0 = a;
    entry.unknown10 = b;
    entry.unknown30 = -1.0f;
    entry.unknown98.clear();
    return self->entryCount;
}

/* FUN_0035afe0: the append of one entry to an array of entries (the block
 * grown by half the count plus one, at most 0x5d17 entries a step, 16-byte
 * aligned), the entry's copy constructor FUN_01347e20 called last */
// NONMATCHING: FUN_0035afe0: the copy constructor (FUN_01347e20, 0xfe bytes) is inlined here, the base's
// `jmp 0x1347e20`: its one caller in the unit and in the module is this append, so the inliner's last-call
// bonus takes it. The base has a second caller, FUN_00359e50 (0xb0c bytes, not written), which keeps it out
// of line. Next: write FUN_00359e50 (or its unit), then both rows (FUN_0035afe0, and FUN_01347e20 as
// _ZN13Entry00c8b0d0C2ERKS_) are expected from the module.
template void Array05943280<Entry00c8b0d0>::push(const Entry00c8b0d0 &value);
