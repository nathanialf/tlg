/* src/include/tlg_game_grid00342f30.h: a grid of nine areas, three by
 * three around the middle one (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_GRID00342F30_H
#define TLG_GAME_GRID00342F30_H

#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a cell of an area's grid (0x40 bytes): a length at +0x0
 * (FUN_0033d700 hands it out with the point), its byte at +0x4 set where
 * the cell is closed, its point at +0x10, a second point at +0x30 */
struct Cell00342f30 { /* derived name */
    float length;     /* +0x0 */
    u8 closed;        /* +0x4 */
    u8 unknown5[0xb];
    Float4A position; /* +0x10 */
    u8 unknown20[0x10];
    Float4A other; /* +0x30 */
};

/* derived names: one of the grid's areas (0x70 bytes from +0x40 of the
 * grid): in use when +0x0 is set, its row width at +0x4 (FUN_0033d9e0
 * splits a cell's index by it; the cells are square, as many rows as
 * columns), its corners at +0x10 and +0x20 (x and z read), its cells at
 * +0x48 */
struct Area00342f30 { /* derived name */
    int used;         /* +0x0 */
    u32 width;        /* +0x4 */
    u8 unknown8[0x8];
    Float4 min; /* +0x10 */
    Float4 max; /* +0x20 */
    u8 unknown30[0x18];
    Cell00342f30 *cells; /* +0x48 */
    u8 unknown50[0x20];
};

/* derived names: the nine areas from +0x40, the middle one (index 4) the
 * one the others are placed around (FUN_0033d9e0) */
struct Grid00342f30 { /* derived name */
    u8 unknown0[0x40];
    Area00342f30 areas[9]; /* +0x40 */
};

/* derived names: the area and the cell found `dx` and `dy` cells from the
 * cell `cell` of the area `area`, written to the last two; false when there
 * is none (leaf_0033d9e0.cpp) */
int FUN_0033d9e0(Grid00342f30 *grid, int area, int cell, int dx, int dy, int *foundArea,
                 int *foundCell); /* derived name */

#endif
