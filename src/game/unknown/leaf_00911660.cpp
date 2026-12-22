/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"

/* derived names: for a block that is not null, calls slot 6 of the owner the
 * table at 0x5943280 gives for the index at +0x2 of the 16-byte header before
 * the block, with the block and 1, a tail call: the free function of the pair
 * FUN_001db8b0 stores at 0x17ac6a0 (its allocation function FUN_00911630; lea
 * at 0x1dda28). The return type is not traced
 * (FUN_013cbf80 is the same call). */
void FUN_00911660(void *block) /* derived name */
{
    if (block)
        D_5943280[(static_cast<BlockHeader05943280 *>(block) - 1)->owner].get()->slot6(block, 1);
}
