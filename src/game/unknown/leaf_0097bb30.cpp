/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_grid0097bb30.h"

/* derived name: the neighbour of the cell at an index in one of four
 * directions (0 to 3, the jump table 0x1558bc4: the row above, the row
 * below, the next column, the previous column), null past the grid's edge
 * or with no cells; an index is clamped to the grid as the cell is taken.
 * With the last argument 1 a cell whose int at +0x24 is zero gives null. */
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
        if (static_cast<int>(grid->width * grid->height) <= target)
            return nullptr;
        cell = grid->cell(target);
        break;
    case 2: {
        int column = current % grid->width;
        if (grid->width <= column + 1)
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
    if (active != 1 || !cell)
        return cell;
    return cell->unknown24 == 0 ? nullptr : cell;
}
