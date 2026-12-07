/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a9a38.h"
#include "tlg_math.h"

/* the entries of the array at +0x1820 of Object016a9a38 (its header):
 * FUN_004303d0 (Object016a9a38::clearTargets) empties the array through
 * this body (a tail call at its end) */

// NONMATCHING: register assignment only: the base holds the block in rdx and the entry's
// Name index in rcx inside the loop, the build the other way round (same instructions and
// size; 0x4aaa20, the same body over 8-byte entries, is equal)
// Round 507D: the block (from its load) and the Name index (from its load) are global ranges of
// equal size (176 slots) here, so the lower virtual register, the block, is assigned first and
// takes rcx; the base's order assigns the index first, as it would with the block loaded after the
// offset's lea and shl (a shorter range).
/* FUN_004620a0: the array emptied and its block given back: each entry's
 * Name released (the array and the count read again at each one), the
 * count cleared, then a capacity that is not zero cleared and the block
 * reallocated to no bytes */
template void Array05943280<Entry016a9a38_1820>::clear();

/* derived names: the object FUN_0072e720 fills, its entries at +0x1820 */
struct Owner0045f700 { /* derived name */
    u8 unknown0[0x1820];
    Array05943280<Entry016a9a38_1820> entries; /* +0x1820 */
};

// NONMATCHING: 35/139, 508 bytes vs 487 (round 1274C): the append is pushOwned(), its growth looking
// the block's owner up with the base's null default (`movzx edx, byte [rsi-0x10]; cmp edx, 0xa`);
// left is register choice from the entry's name raise on (the base `mov rbx, rdi; xor edi, edi`,
// the build `xor r15d, r15d`) and the live values spilled in each arm of the growth
/* FUN_0045f700: an entry of the kind, the name and the two points made
 * and appended to the object's entries */
void FUN_0045f700(Owner0045f700 *owner, int kind, const Name &name, const Float4A &a,
                  const Float4A &b)
{
    Entry016a9a38_1820 entry;
    entry.unknown0 = kind;
    entry.name4 = name;
    entry.unknown10 = a;
    entry.unknown20 = b;
    owner->entries.pushOwned(entry);
}
