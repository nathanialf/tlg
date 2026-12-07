/* src/include/tlg_game_grid0097bb30.h: a grid of 64-byte cells
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_GRID0097BB30_H
#define TLG_GAME_GRID0097BB30_H

#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: a cell of the grid, 64 bytes: a float at +0x4 (compared
 * with the grid's +0x90 by FUN_00978520), whether it is open at +0x24 (a
 * cell whose int is zero stops a walk, FUN_0097bb30 and FUN_00978520) and
 * whether the fill reached it at +0x28 */
struct Cell0097bb30 { /* derived name */
    u8 unknown0[0x4];
    float unknown4; /* +0x4 */
    u8 unknown8[0x1c];
    int unknown24; /* +0x24: open */
    int visited;   /* +0x28 */
    int unknown2c; /* +0x2c: set on the fill's first cell */
    u8 unknown30[0x10];
};

/* derived names: the grid: the array of cells at +0xc0, its width at +0xf4
 * and its height at +0xfc; the point a fill starts from at +0x30 (the
 * argument's, else +0x40 in state 4 or +0x50), the state at +0x1d0 (5: no
 * fill), the fill made only with 1 at +0x104, whether it reached nothing
 * at +0x94. What else it holds is not traced. */
struct Grid0097bb30 { /* derived name */
    u8 unknown0[0x30];
    Float4A point30; /* +0x30 */
    Float4A point40; /* +0x40 */
    Float4A point50; /* +0x50 */
    u8 unknown60[0x30];
    float unknown90; /* +0x90 */
    int empty94;     /* +0x94 */
    u8 unknown98[0x28];
    Cell0097bb30 *cells; /* +0xc0 */
    u8 unknownc8[0xf4 - 0xc8];
    int width; /* +0xf4 */
    u8 unknownf8[0x4];
    unsigned
        height; /* +0xfc: unsigned (the products with the width carry no nsw: `imul r12d, ecx` then `movsxd` at 0x97882f) */
    u8 unknown100[0x4];
    int unknown104; /* +0x104 */
    u8 unknown108[0x1d0 - 0x108];
    int state; /* +0x1d0 */

    /* the cell at an index clamped to the grid */
    Cell0097bb30 *cell(int index) /* derived name */
    {
        int last = width * height - 1;
        if (index < 0)
            index = 0;
        else if (index > last)
            index = last;
        return &cells[index];
    }

    /* the column of a cell's index (the index taken unsigned: `div`) */
    int column(unsigned index) const /* derived name */
    {
        return index % width;
    }
};

/* derived name: the index of the cell a point lies in (0x97b790, not
 * written) */
int FUN_0097b790(Grid0097bb30 *grid, const Float4A *point, int unknown2);

#endif
