/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <stdlib.h>

#include "tlg_game_block.h"

/* derived names: a release callback FUN_00eb45d0 stores at 0x57ad998, beside
 * the pointer it stores at 0x57ad990: the body of the release functions of
 * the record at 0x168c108 (leaf_001afc60.cpp). For a block that is not null
 * whose 16-byte header has the tag 10, calls slot 6 of the owner the table at
 * 0x5943280 gives for the index at +0x2 of the header, with the block and 1,
 * a tail call; any other block, or one whose owner is null, goes to free. The
 * callback's signature is taken from its body. */
void FUN_00ebf3f0(void *block) /* derived name */
{
    if (!block)
        return;
    const BlockHeader05943280 *header = static_cast<BlockHeader05943280 *>(block) - 1;
    if (header->tag == 10) {
        Owner05943280 *owner = D_5943280[header->owner].get();
        if (owner) {
            owner->slot6(block, 1);
            return;
        }
    }
    free(block);
}
