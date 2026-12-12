/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object00c14000.h"

/* derived name: a block of count transforms from the heap given (the
 * thread's with none). The block's own entry is made first (three vectors
 * of (0, 0, 0, 1) and two zero words), then every entry's second word is
 * cleared, then every entry is set to the identity with flags as its first
 * word. */
// NONMATCHING: 267 bytes for 267, 56 of 70 instructions single-unit (round 1768F, 2 compiles and one IR
// reading). Three residuals: (1) the thread's heap is read through __tls_get_addr in a unit alone (the
// module has the base's `fs:[0]` form: a mini with leaf_0139e0d0.cpp); (2) the first entry's third
// vector is stored unaligned in the base (`vmovups [rax+0x30]`, 0xbeeeb3) and aligned here: cookbook
// 1650E-1's class (a constructor's lanes stored with a float's alignment; the loop's later store is
// aligned in both), so the first entry is built by a constructor of its own that the model lacks;
// (3) the second loop's pointer starts at the entry's first word in the base (`lea rcx, [rax+0x40]`,
// stores at -0x30, -0x10, 0) and at the entry here: LSR keeps this loop's pointer as an increment chain
// (three constant steps and the phi), where the base's loop was solved by cost (the +0x40 start is
// the cheapest immediate sum for stores at +0x10, +0x30, +0x40). Lead: the loop's addresses not all
// taken from one walking pointer.
Transforms00beee10 *FUN_00beee10(Owner05943280 *heap, int count, int flags)
{
    const int more = count - 1 < 0 ? 0 : count - 1;
    const unsigned size = sizeof(Transforms00beee10) + more * sizeof(Entry00c14000);
    Transforms00beee10 *block = static_cast<Transforms00beee10 *>(heap ? heap->slot4(size, 16, 1)
                                                                       : allocateBlock(size, 16));
    block->count = count;
    block->entries[0].transform.position.set(0.0f, 0.0f, 0.0f, 1.0f);
    block->entries[0].transform.rotation.set(0.0f, 0.0f, 0.0f, 1.0f);
    block->entries[0].transform.scale.set(0.0f, 0.0f, 0.0f, 1.0f);
    block->entries[0].unknown30 = 0;
    block->entries[0].unknown34 = 0;
    Entry00c14000 *entry = block->entries;
    for (u32 i = 0; i < count; i++, entry++)
        entry->unknown34 = 0;
    entry = block->entries;
    for (u32 i = 0; i < count; i++, entry++) {
        entry->transform.position.set(0.0f, 0.0f, 0.0f, 1.0f);
        entry->transform.rotation.set(0.0f, 0.0f, 0.0f, 1.0f);
        entry->transform.scale.set(1.0f, 1.0f, 1.0f, 1.0f);
        entry->unknown30 = flags;
    }
    return block;
}
