/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_libc.h"

/* derived names: the script VM's allocation function (Lua's lua_Alloc:
 * user data, block, old size, new size), stored at +0x8 of the settings
 * record FUN_00c83870 builds (leaf_00c91b30.cpp): the user data is the heap.
 * A new block of the new size from the heap's slot 4 (alignment 0x20, none
 * for a size whose low 32 bits are 0), the old block's bytes copied in and
 * the old block given back to its owner's slot 6; a size of 0 gives the old
 * block back only. The owner is the header's, untested. */
static void giveBack(void *block) /* derived name */
{
    D_5943280[(static_cast<BlockHeader05943280 *>(block) - 1)->owner].get()->slot6(block, 1);
}

void *FUN_00c91a90(void *user, void *block, size_t oldSize, size_t newSize) /* derived name */
{
    if (!newSize) {
        if (block)
            giveBack(block);
        return 0;
    }
    Owner05943280 *heap = static_cast<Owner05943280 *>(user);
    const unsigned size = unsigned(newSize);
    void *result = 0;
    if (size)
        result = heap->slot4(size, 0x20, 1);
    if (block && oldSize) {
        memcpy(result, block, unsigned(oldSize));
        giveBack(block);
    }
    return result;
}
