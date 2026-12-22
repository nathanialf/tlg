/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"

/* derived names: for a block that is not null, calls slot 6 of the owner the
 * table at 0x5943280 gives for the index at +0x2 of the 16-byte header before
 * the block, with the block and 1, a tail call; slot 3 of the vtable at
 * 0x16d3308 (its pointer at 0x16d3330), stored by FUN_00e99520. The object
 * itself is not read. The table is the game's object; the owner's class and
 * the return type are not traced. FUN_00911660 is the same call on its first
 * argument. */
struct Object013cbf80; /* derived name */

void FUN_013cbf80(Object013cbf80 *, void *block) /* derived name */
{
    if (block)
        D_5943280[(static_cast<BlockHeader05943280 *>(block) - 1)->owner].get()->slot6(block, 1);
}
