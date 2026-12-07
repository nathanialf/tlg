/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_grid0097bb30.h"

/* derived name: the neighbour of the cell at an index in one of four
 * directions (0 to 3, the jump table 0x1558bc4: the row above, the row
 * below, the next column, the previous column), null past the grid's edge
 * or with no cells; an index is clamped to the grid as the cell is taken.
 * With the last argument 1 a cell whose int at +0x24 is zero gives null. */
// NONMATCHING: the clamp's compare: the base tests index <= last (decl, cmp, cmovle) where the
// build tests index < width * height (InstCombine's icmp sgt X, (Y + -1) -> icmp sge X, Y, absent
// from 3.6.2), and in the row below the build drops the clamp to last (sar, andn) and places the
// case last; a probe with last computed unsigned was not equal either. Round 1445C: with the height
// unsigned (tlg_game_grid0097bb30.h, from FUN_00978520's 32-bit product) 50/75, 231 bytes for 240: the
// clamp is now `dec; cmp; cmovg` against the base's `cmp; cmovle`, the operands the other way, the same
// mirrored compares as FUN_00978520's draft
Cell0097bb30 *FUN_0097bb30(Grid0097bb30 *grid, const unsigned &index, int direction,
                           int active) /* derived name */
{
    if (!grid->cells)
        return nullptr;
    unsigned current = index;
    int target;
    Cell0097bb30 *cell;
    switch (direction) {
    case 0:
        target = current - grid->width;
        if (target < 0)
            return nullptr;
        cell = grid->cell(target);
        break;
    case 1:
        target = current + grid->width;
        if (target >= grid->width * grid->height)
            return nullptr;
        cell = grid->cell(target);
        break;
    case 2: {
        int column = current % grid->width;
        if (column + 1 >= grid->width)
            return nullptr;
        cell = grid->cell(current + 1);
        break;
    }
    case 3: {
        int column = current % grid->width;
        if (column <= 0)
            return nullptr;
        cell = grid->cell(current - 1);
        break;
    }
    default:
        return nullptr;
    }
    if (active == 1 && cell && !cell->unknown24)
        return nullptr;
    return cell;
}
