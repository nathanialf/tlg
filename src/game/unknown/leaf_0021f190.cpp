/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"

/* derived name: a block given back to the heap that owns it (its header's
 * owner, no tag tested) */
static inline void releaseToOwner(void *block)
{
    if (block)
        D_5943280[(static_cast<BlockHeader05943280 *>(block) - 1)->owner].get()->slot6(block, 1);
}

void Object0021e350::FUN_0021f190()
{
    if (!cells)
        return;
    if (heap0) {
        for (u32 i = 0; i < size[0] * size[1] * size[2]; ++i) {
            if (cells[i]) {
                cells[i]->~Cell0021f190();
                releaseToOwner(cells[i]);
            }
        }
        releaseToOwner(cells);
    } else {
        for (u32 i = 0; i < size[0] * size[1] * size[2]; ++i) {
            Cell0021f190 *cell = cells[i];
            if (cell)
                delete cell;
        }
        FUN_00ebf3f0(cells);
    }
    cells = 0;
}
