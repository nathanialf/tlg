/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry004aaa20.h"

/* FUN_004aaa20: the array emptied and its block given back: each entry's
 * Name released (the array and the count read again at each one), the
 * count cleared, then a capacity that is not zero cleared and the block
 * reallocated to no bytes */
void Entries004aaa20::clear()
{
    for (unsigned i = 0; i < count; ++i)
        data[i].~Entry004aaa20();
    count = 0;
    if (capacity != 0) {
        capacity = 0;
        data = static_cast<Entry004aaa20 *>(
            reallocateBlock(data, 0, alignof(Entry004aaa20), D_5943280[allocator].get()));
    }
}
