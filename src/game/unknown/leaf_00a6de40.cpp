/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"

/* derived name: a block given back to the heap that owns it (0xa6dec8 to
 * 0xa6dee0, 0xa6dfa3 to 0xa6dfdf) */
static inline void releaseToOwner(void *block)
{
    if (block)
        ownerOfBlock(block)->slot6(block, 1);
}

/* derived name: a square grid of cells (size by size) emptied as
 * FUN_0021f190 empties its box: with a heap each cell destroyed and given
 * back to its owner, else deleted, then the grid's block given back
 * (callers FUN_00208ba0, FUN_00a6ad30, FUN_00a72830) */
void FUN_00a6de40(Cell0021f190 **cells, u32 size, const Owner05943280 *heap) /* derived name */
{
    if (heap) {
        for (u32 i = 0; i < size * size; ++i) {
            if (cells[i]) {
                cells[i]->~Cell0021f190();
                releaseToOwner(cells[i]);
            }
        }
        releaseToOwner(cells);
    } else {
        for (u32 i = 0; i < size * size; ++i) {
            Cell0021f190 *cell = cells[i];
            if (cell)
                delete cell;
        }
        FUN_00ebf3f0(cells);
    }
}
