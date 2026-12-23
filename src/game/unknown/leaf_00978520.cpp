/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_grid0097bb30.h"

/* derived name: a cell reached by the fill: counted the first time */
static inline void visit(Grid0097bb30 *grid, int index, int &count)
{
    if (!grid->cells[index].visited) {
        ++count;
        grid->cells[index].visited = 1;
    }
}

/* derived name: the open cells of a row either side of a cell, up to the
 * first closed one each way */
static inline void fillRow(Grid0097bb30 *grid, int index, int &count)
{
    const int column = grid->column(index);
    for (int k = column; k >= 0; --k) {
        const int at = index - column + k;
        if (!grid->cells[at].unknown24)
            break;
        visit(grid, at, count);
    }
    for (int k = grid->column(index); k < grid->width; ++k) {
        const int at = index - column + k;
        if (!grid->cells[at].unknown24)
            break;
        visit(grid, at, count);
    }
}

/* derived name: the open cells of a column above and below a cell, up to
 * the first closed one each way */
static inline void fillColumn(Grid0097bb30 *grid, int index, int &count)
{
    const int total = grid->width * grid->height;
    for (int j = index; j >= 0; j -= grid->width) {
        if (!grid->cells[j].unknown24)
            break;
        visit(grid, j, count);
    }
    for (int j = index; j < total; j += grid->width) {
        if (!grid->cells[j].unknown24)
            break;
        visit(grid, j, count);
    }
}

/* derived names: the grid filled from a point (the argument, else the
 * grid's +0x40 in state 4 or its +0x50; nothing in state 5), kept at +0x30:
 * with 1 at +0x104, from the point's cell the open cells of its column and
 * of each row they reach, then of its row and of each column they reach,
 * are marked reached and counted; the first cell then stays open when the
 * grid's +0x90 is not above its float, and +0x94 tells whether nothing was
 * reached (called by FUN_0112bcd0) */
// NONMATCHING: 1254 bytes for 1251, every block the base's (round 1445C, 4 compiles): the down loops' compares
// have their operands the other way (the first part's guard `cmp r11d, r10d; jle` at 0x9786cb, the total on
// the left; the column's `cmp rsi, rax; jge` at 0x978877, the index on the left: here both mirrored), the
// counter's zeroing (0x9785d9) and two sign extensions scheduled apart. The height unsigned gave the 32-bit
// product; FUN_0097b790 returning 64 bits (compiled once) breaks the start's registers.
void FUN_00978520(Grid0097bb30 *grid, const Float4A *point) /* derived name */
{
    if (grid->aiStatus == 5)
        return;
    if (point)
        grid->point30 = *point;
    else
        grid->point30 = grid->aiStatus == 4 ? grid->point40 : grid->point50;
    if (grid->unknown104 != 1)
        return;
    int count = 0;
    const int start = FUN_0097b790(grid, &grid->point30, 0);
    grid->cells[start].unknown24 = 1;
    grid->cells[start].unknown2c = 1;
    grid->cells[start].visited = 1;
    const int total = grid->width * grid->height;
    for (int i = start; i >= 0; i -= grid->width) {
        if (!grid->cells[i].unknown24)
            break;
        visit(grid, i, count);
        fillRow(grid, i, count);
    }
    for (int i = start; i < total; i += grid->width) {
        if (!grid->cells[i].unknown24)
            break;
        visit(grid, i, count);
        fillRow(grid, i, count);
    }
    const int column = grid->column(start);
    const int rowStart = start - column;
    for (int c = column; c >= 0; --c) {
        const int index = rowStart + c;
        if (!grid->cells[index].unknown24)
            break;
        visit(grid, index, count);
        fillColumn(grid, index, count);
    }
    for (int c = grid->column(start); c < grid->width; ++c) {
        const int index = rowStart + c;
        if (!grid->cells[index].unknown24)
            break;
        visit(grid, index, count);
        fillColumn(grid, index, count);
    }
    grid->cells[start].unknown24 = grid->safeDistance <= grid->cells[start].unknown4;
    if (grid->cells[start].unknown24 == 1)
        ++count;
    grid->isClose = count == 0;
}
