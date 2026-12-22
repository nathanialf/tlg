/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_math.h"
#include "tlg_game_part0134af20.h"

/* derived names: appends an entry to the current one of two sets of 64
 * (the set's index at +0x68b4, the count at +0x68b0): the two vectors
 * copied in, the float at +0x30 set to -1 and the counted reference at
 * +0x98 emptied by compare-and-swap; returns the count after, or 0 when
 * the set is full. The 0xb0-byte entry is the one FUN_00373200 empties
 * four of (its float at +0x30, its reference at +0x98); the owner and the
 * entry's other members are not traced. */

struct Object00c8b0d0 { /* derived name */
    u8 unknown0[0x10b0];
    Member013455b0 entries[2][64]; /* +0x10b0 */
    unsigned entryCount;           /* +0x68b0 */
    unsigned current;              /* +0x68b4 */
};

unsigned FUN_00c8b0d0(Object00c8b0d0 *self, const Float4A &a, const Float4A &b) /* derived name */
{
    if (self->entryCount >= 64)
        return 0;
    const unsigned index = self->entryCount++;
    Member013455b0 &entry = self->entries[self->current][index];
    entry.rotation0 = a;
    entry.rotation10 = b;
    entry.record20.unknown10 = -1.0f;
    entry.record20.unknown78.clear();
    return self->entryCount;
}

/* FUN_0035afe0: the append of one member to an array of them (the block
 * grown by half the count plus one, at most 0x5d17 members a step, 16-byte
 * aligned), the member's copy constructor FUN_01347e20 called last, out of
 * line (tlg_game_part0134af20.h); its other caller is FUN_00359e50
 * (leaf_00359e50.cpp) */
template void Array05943280<Member013455b0>::push(const Member013455b0 &value);
