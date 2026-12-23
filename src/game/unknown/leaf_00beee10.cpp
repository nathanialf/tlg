/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object00c14000.h"

/* derived name: a row's four lanes (0, 0, 0, 1), each through the
 * subscript: the first entry's third row is stored at a float's alignment
 * (`vmovups [rax+0x30]`, 0xbeeeb3), the loop's at the row's (0xbeeef5) */
static inline void makeOrigin(Float4A &row)
{
    row[0] = 0.0f;
    row[1] = 0.0f;
    row[2] = 0.0f;
    row[3] = 1.0f;
}

/* derived name: a block of count transforms from the heap given (the
 * thread's with none). The block's own entry is made first (three vectors
 * of (0, 0, 0, 1) and two zero words), then every entry's second word is
 * cleared, then every entry is set to the identity with flags as its first
 * word. */
Transforms00beee10 *FUN_00beee10(Owner05943280 *heap, int count, int flags)
{
    const int more = count - 1 < 0 ? 0 : count - 1;
    const unsigned size = sizeof(Transforms00beee10) + more * sizeof(Entry00c14000);
    Transforms00beee10 *block = static_cast<Transforms00beee10 *>(heap ? heap->slot4(size, 16, 1)
                                                                       : allocateBlock(size, 16));
    block->count = count;
    makeOrigin(block->entries[0].transform.position);
    makeOrigin(block->entries[0].transform.rotation.xyzw);
    makeOrigin(block->entries[0].transform.scale);
    block->entries[0].unknown30 = 0;
    block->entries[0].unknown34 = 0;
    for (u32 i = 0; i < count; ++i)
        block->entries[i].unknown34 = 0;
    for (u32 i = 0; i < count; ++i) {
        Entry00c14000 &entry = block->entries[i];
        entry.transform.position.set(0.0f, 0.0f, 0.0f, 1.0f);
        entry.transform.rotation.xyzw.set(0.0f, 0.0f, 0.0f, 1.0f);
        entry.transform.scale.set(1.0f, 1.0f, 1.0f, 1.0f);
        entry.unknown30 = flags;
    }
    return block;
}
