/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"

/* derived name: a block given back to the heap that owns it (its header's
 * owner, no tag tested; leaf_0021f190.cpp's) */
static inline void releaseToOwner(void *block)
{
    if (block)
        D_5943280[(static_cast<BlockHeader05943280 *>(block) - 1)->owner].get()->slot6(block, 1);
}

/* derived name: a square grid of cells (size by size) emptied as
 * FUN_0021f190 empties its box: with a heap each cell destroyed and given
 * back to its owner, else deleted, then the grid's block given back
 * (callers FUN_00208ba0, FUN_00a6ad30, FUN_00a72830) */
// NONMATCHING: 102/131 in a mini with leaf_00ebf3f0.cpp (one compile), 422 bytes for 432. Left:
// the grid's own release in the heap's way forms its header null-preserving (`lea rax, [r14-0x10];
// test r14, r14; cmove rax, r14; movzx eax, word [rax+2]`) where releaseToOwner reads [r14-0xe]:
// a cast with an offset (a static_cast between a block and a class 16 bytes into it) is the
// lead; each cell's release reads it plainly, as here.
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
