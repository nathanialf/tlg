/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a cell of an area's grid (0x40 bytes), its byte at +0x4
 * set where the cell is closed */
struct Cell00342f30 { /* derived name */
    u8 unknown0[0x4];
    u8 closed; /* +0x4 */
    u8 unknown5[0x3b];
};

/* derived names: one of the grid's areas (0x70 bytes from +0x40 of the
 * grid): in use when +0x0 is set, its row width at +0x4 (FUN_0033d9e0
 * splits a cell's index by it), its cells at +0x48 */
struct Area00342f30 { /* derived name */
    int used;         /* +0x0 */
    u32 width;        /* +0x4 */
    u8 unknown8[0x40];
    Cell00342f30 *cells; /* +0x48 */
    u8 unknown50[0x20];
};

struct Grid00342f30 { /* derived name */
    u8 unknown0[0x40];
    Area00342f30 areas[4]; /* +0x40 */
};

/* derived names: the area and the cell found `dx` and `dy` cells from the
 * cell `cell` of the area `area`, written to the last two; false when there
 * is none (0x1d3 bytes, not written) */
int FUN_0033d9e0(Grid00342f30 *grid, int area, u32 cell, int dx, int dy, int *foundArea,
                 int *foundCell); /* derived name */

/* derived names: whether the way from the cell `cell` of the area `area`
 * towards the cell `dx` and `dy` away is open for the cell itself and the
 * two after it on the same line: each open cell is counted in `count`, a
 * closed one ends the answer false, the edge of the grid true (counted). A
 * zero step, or no cell at the first place, answers false. FUN_0033eac0
 * calls it five times. */
// NONMATCHING: 466 bytes = 466, 111 of 123: in the two later probes the area's index is loaded into rax
// and the cell's into rcx in the base, the other way round here (as at the first probe in both)
int FUN_00342f30(Grid00342f30 *grid, int area, u32 cell, int dx, int dy,
                 int *count) /* derived name */
{
    *count = 0;
    if (dx == 0 && dy == 0)
        return 0;
    int foundArea = -1;
    int foundCell = -1;
    if (!FUN_0033d9e0(grid, area, cell, dx, dy, &foundArea, &foundCell))
        return 0;
    const Cell00342f30 *found = &grid->areas[foundArea].cells[foundCell];
    if (!found)
        return 1;
    if (found->closed)
        return 0;
    ++*count;
    const int stepX = dx == 0 ? 0 : dx > 0 ? 1 : -1;
    const int stepY = dy == 0 ? 0 : dy > 0 ? 1 : -1;
    for (int i = 1; i < 3; ++i) {
        int nextArea = -1;
        int nextCell = -1;
        if (!FUN_0033d9e0(grid, area, cell, dx + i * stepX, dy + i * stepY, &nextArea, &nextCell)) {
            ++*count;
            return 1;
        }
        if (grid->areas[nextArea].cells[nextCell].closed)
            return 0;
        ++*count;
    }
    return 1;
}
